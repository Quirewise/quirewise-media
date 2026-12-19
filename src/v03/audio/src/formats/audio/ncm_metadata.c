/* NCM metadata (JSON) parsing, metadata decryption and payload decryption. */

#include <stdlib.h>
#include <string.h>

#include "audio_backend.h"
#include "ncm_crypto.h"
#include "../../core/byte_utils.h"
#include "ncm_metadata.h"

typedef struct QwNcmJsonParser {
    const uint8_t *data;
    size_t size;
    size_t position;
} QwNcmJsonParser;

static const uint8_t ncm_magic[8] = {'C','T','E','N','F','D','A','M'};
static const uint8_t ncm_core_key[16] = {
    'h','z','H','R','A','m','s','o','5','k','I','n','b','a','x','W'
};
#if !defined(QUIREWISE_MEDIA_ENCRYPTED_MUSIC_PARSER_ONLY)
QW_MEDIA_LOCAL void ncm_metadata_clear(QwNcmMetadata *metadata)
{
    if (!metadata) return;
    free(metadata->title);
    free(metadata->artist);
    free(metadata->album);
    memset(metadata, 0, sizeof(*metadata));
}
#endif

QW_MEDIA_LOCAL int valid_ncm(const void *data, size_t size)
{
    return data && size >= 8u && memcmp(data, ncm_magic, sizeof(ncm_magic)) == 0;
}


static void ncm_json_skip_space(QwNcmJsonParser *parser)
{
    while (parser->position < parser->size) {
        uint8_t ch = parser->data[parser->position];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') break;
        ++parser->position;
    }
}

static int ncm_json_hex(uint8_t ch)
{
    if (ch >= '0' && ch <= '9') return ch - '0';
    if (ch >= 'a' && ch <= 'f') return ch - 'a' + 10;
    if (ch >= 'A' && ch <= 'F') return ch - 'A' + 10;
    return -1;
}

static int ncm_json_read_u16(QwNcmJsonParser *parser, uint16_t *value)
{
    uint16_t result = 0;
    if (!parser || !value || parser->size - parser->position < 4u) return 0;
    for (size_t i = 0; i < 4u; ++i) {
        int digit = ncm_json_hex(parser->data[parser->position + i]);
        if (digit < 0) return 0;
        result = (uint16_t)((result << 4) | (uint16_t)digit);
    }
    parser->position += 4u;
    *value = result;
    return 1;
}

static size_t ncm_json_write_utf8(uint8_t *output, uint32_t codepoint)
{
    if (codepoint <= 0x7fu) {
        output[0] = (uint8_t)codepoint;
        return 1u;
    }
    if (codepoint <= 0x7ffu) {
        output[0] = (uint8_t)(0xc0u | (codepoint >> 6));
        output[1] = (uint8_t)(0x80u | (codepoint & 0x3fu));
        return 2u;
    }
    if (codepoint <= 0xffffu) {
        output[0] = (uint8_t)(0xe0u | (codepoint >> 12));
        output[1] = (uint8_t)(0x80u | ((codepoint >> 6) & 0x3fu));
        output[2] = (uint8_t)(0x80u | (codepoint & 0x3fu));
        return 3u;
    }
    output[0] = (uint8_t)(0xf0u | (codepoint >> 18));
    output[1] = (uint8_t)(0x80u | ((codepoint >> 12) & 0x3fu));
    output[2] = (uint8_t)(0x80u | ((codepoint >> 6) & 0x3fu));
    output[3] = (uint8_t)(0x80u | (codepoint & 0x3fu));
    return 4u;
}

static int ncm_json_read_string(QwNcmJsonParser *parser, char **out)
{
    size_t remaining;
    size_t used = 0;
    uint8_t *text;

    if (!parser || !out || parser->position >= parser->size ||
        parser->data[parser->position] != '"') return 0;
    remaining = parser->size - parser->position;
    if (remaining == SIZE_MAX) return 0;
    text = (uint8_t *)malloc(remaining + 1u);
    if (!text) return 0;
    ++parser->position;

    while (parser->position < parser->size) {
        uint8_t ch = parser->data[parser->position++];
        if (ch == '"') {
            text[used] = '\0';
            *out = (char *)text;
            return 1;
        }
        if (ch < 0x20u) break;
        if (ch != '\\') {
            text[used++] = ch;
            continue;
        }
        if (parser->position >= parser->size) break;
        ch = parser->data[parser->position++];
        switch (ch) {
        case '"': case '\\': case '/': text[used++] = ch; break;
        case 'b': text[used++] = '\b'; break;
        case 'f': text[used++] = '\f'; break;
        case 'n': text[used++] = '\n'; break;
        case 'r': text[used++] = '\r'; break;
        case 't': text[used++] = '\t'; break;
        case 'u': {
            uint16_t first;
            uint32_t codepoint;
            if (!ncm_json_read_u16(parser, &first)) goto invalid;
            if (first >= 0xd800u && first <= 0xdbffu) {
                uint16_t second;
                if (parser->size - parser->position < 2u ||
                    parser->data[parser->position] != '\\' ||
                    parser->data[parser->position + 1u] != 'u') goto invalid;
                parser->position += 2u;
                if (!ncm_json_read_u16(parser, &second) ||
                    second < 0xdc00u || second > 0xdfffu) goto invalid;
                codepoint = 0x10000u +
                    (((uint32_t)first - 0xd800u) << 10) +
                    ((uint32_t)second - 0xdc00u);
            } else {
                if (first >= 0xdc00u && first <= 0xdfffu) goto invalid;
                codepoint = first;
            }
            used += ncm_json_write_utf8(text + used, codepoint);
            break;
        }
        default: goto invalid;
        }
    }

invalid:
    free(text);
    return 0;
}

static int ncm_json_skip_value(QwNcmJsonParser *parser, unsigned depth)
{
    uint8_t open;
    if (!parser || depth > 64u) return 0;
    ncm_json_skip_space(parser);
    if (parser->position >= parser->size) return 0;
    open = parser->data[parser->position];
    if (open == '"') {
        char *discard = NULL;
        int rc = ncm_json_read_string(parser, &discard);
        free(discard);
        return rc;
    }
    if (open == '{' || open == '[') {
        uint8_t close = open == '{' ? '}' : ']';
        ++parser->position;
        ncm_json_skip_space(parser);
        if (parser->position < parser->size &&
            parser->data[parser->position] == close) {
            ++parser->position;
            return 1;
        }
        for (;;) {
            if (open == '{') {
                char *key = NULL;
                if (!ncm_json_read_string(parser, &key)) return 0;
                free(key);
                ncm_json_skip_space(parser);
                if (parser->position >= parser->size ||
                    parser->data[parser->position++] != ':') return 0;
            }
            if (!ncm_json_skip_value(parser, depth + 1u)) return 0;
            ncm_json_skip_space(parser);
            if (parser->position >= parser->size) return 0;
            if (parser->data[parser->position] == close) {
                ++parser->position;
                return 1;
            }
            if (parser->data[parser->position++] != ',') return 0;
            ncm_json_skip_space(parser);
        }
    }
    {
        size_t start = parser->position;
        while (parser->position < parser->size) {
            uint8_t ch = parser->data[parser->position];
            if (ch == ',' || ch == ']' || ch == '}' || ch == ' ' ||
                ch == '\t' || ch == '\r' || ch == '\n') break;
            ++parser->position;
        }
        return parser->position > start;
    }
}

static int ncm_json_read_artist(QwNcmJsonParser *parser, char **artist)
{
    char *first_artist = NULL;
    if (parser->position >= parser->size ||
        parser->data[parser->position] != '[') {
        return ncm_json_skip_value(parser, 0u);
    }
    ++parser->position;
    ncm_json_skip_space(parser);
    if (parser->position < parser->size && parser->data[parser->position] == ']') {
        ++parser->position;
        return 1;
    }
    if (parser->position < parser->size && parser->data[parser->position] == '[') {
        ++parser->position;
        ncm_json_skip_space(parser);
        if (parser->position < parser->size && parser->data[parser->position] == ']') {
            ++parser->position;
        } else if (parser->position < parser->size && parser->data[parser->position] == '"') {
            if (!ncm_json_read_string(parser, &first_artist)) return 0;
            ncm_json_skip_space(parser);
            while (parser->position < parser->size && parser->data[parser->position] == ',') {
                ++parser->position;
                if (!ncm_json_skip_value(parser, 1u)) goto invalid;
                ncm_json_skip_space(parser);
            }
            if (parser->position >= parser->size || parser->data[parser->position++] != ']')
                goto invalid;
        } else {
            if (!ncm_json_skip_value(parser, 1u)) goto invalid;
            ncm_json_skip_space(parser);
            while (parser->position < parser->size && parser->data[parser->position] == ',') {
                ++parser->position;
                if (!ncm_json_skip_value(parser, 1u)) goto invalid;
                ncm_json_skip_space(parser);
            }
            if (parser->position >= parser->size || parser->data[parser->position++] != ']')
                goto invalid;
        }
    } else if (parser->position < parser->size && parser->data[parser->position] == '"') {
        if (!ncm_json_read_string(parser, &first_artist)) return 0;
    } else if (!ncm_json_skip_value(parser, 0u)) {
        return 0;
    }

    ncm_json_skip_space(parser);
    while (parser->position < parser->size && parser->data[parser->position] == ',') {
        ++parser->position;
        if (!ncm_json_skip_value(parser, 0u)) goto invalid;
        ncm_json_skip_space(parser);
    }
    if (parser->position >= parser->size || parser->data[parser->position++] != ']')
        goto invalid;
    free(*artist);
    *artist = first_artist;
    return 1;

invalid:
    free(first_artist);
    return 0;
}

static int ncm_json_parse_metadata(const uint8_t *data, size_t size,
                                   QwNcmMetadata *metadata)
{
    QwNcmJsonParser parser = {data, size, 0u};
    int valid = 0;
    if (!data || !metadata) return 0;
    ncm_json_skip_space(&parser);
    if (parser.position >= parser.size || parser.data[parser.position++] != '{') return 0;
    ncm_json_skip_space(&parser);
    if (parser.position < parser.size && parser.data[parser.position] == '}') {
        ++parser.position;
        return 1;
    }
    for (;;) {
        char *key = NULL;
        char **target = NULL;
        if (!ncm_json_read_string(&parser, &key)) goto done;
        ncm_json_skip_space(&parser);
        if (parser.position >= parser.size || parser.data[parser.position++] != ':') {
            free(key);
            goto done;
        }
        ncm_json_skip_space(&parser);
        if (strcmp(key, "musicName") == 0) target = &metadata->title;
        else if (strcmp(key, "album") == 0) target = &metadata->album;
        if (strcmp(key, "artist") == 0) {
            if (!ncm_json_read_artist(&parser, &metadata->artist)) {
                free(key);
                goto done;
            }
        } else if (target && parser.position < parser.size &&
                   parser.data[parser.position] == '"') {
            char *value = NULL;
            if (!ncm_json_read_string(&parser, &value)) {
                free(key);
                goto done;
            }
            free(*target);
            *target = value;
        } else if (!ncm_json_skip_value(&parser, 0u)) {
            free(key);
            goto done;
        }
        free(key);
        ncm_json_skip_space(&parser);
        if (parser.position >= parser.size) goto done;
        if (parser.data[parser.position] == '}') {
            ++parser.position;
            ncm_json_skip_space(&parser);
            valid = parser.position == parser.size;
            break;
        }
        if (parser.data[parser.position++] != ',') goto done;
        ncm_json_skip_space(&parser);
    }

done:
    if (!valid) {
        free(metadata->title);
        free(metadata->artist);
        free(metadata->album);
        metadata->title = metadata->artist = metadata->album = NULL;
    }
    return valid;
}

static void ncm_decode_metadata(const uint8_t *input, size_t size,
                                QwNcmMetadata *metadata)
{
    static const uint8_t prefix[] = "163 key(Don't modify):";
    static const uint8_t meta_key[16] = {
        0x23,0x31,0x34,0x6c,0x6a,0x6b,0x5f,0x21,
        0x5c,0x5d,0x26,0x30,0x55,0x3c,0x27,0x28
    };
    uint8_t *encoded = NULL;
    uint8_t *plain = NULL;
    size_t plain_size;

    if (!input || !size || size > NCM_MAX_METADATA_SIZE || !metadata) return;
    encoded = (uint8_t *)malloc(size);
    if (!encoded) return;
    for (size_t i = 0; i < size; ++i) encoded[i] = input[i] ^ 0x63u;
    if (size <= sizeof(prefix) - 1u ||
        memcmp(encoded, prefix, sizeof(prefix) - 1u) != 0 ||
        !base64_decode(encoded + sizeof(prefix) - 1u,
                       size - (sizeof(prefix) - 1u), &plain, &plain_size) ||
        !plain_size || (plain_size & 15u) ||
        !qwmedia_audio_ncm_decrypt_aes_ecb(plain, plain_size, meta_key)) {
        goto done;
    }
    {
        uint8_t padding = plain[plain_size - 1u];
        if (!padding || padding > 16u || padding > plain_size) goto done;
        for (size_t i = 0; i < padding; ++i) {
            if (plain[plain_size - 1u - i] != padding) goto done;
        }
        plain_size -= padding;
    }
    if (plain_size > 6u && memcmp(plain, "music:", 6u) == 0) {
        (void)ncm_json_parse_metadata(plain + 6u, plain_size - 6u, metadata);
    }

done:
    free(encoded);
    free(plain);
}

#if !defined(QUIREWISE_MEDIA_ENCRYPTED_MUSIC_PARSER_ONLY)
QW_MEDIA_LOCAL int ncm_read_metadata(const uint8_t *input,
                             size_t size,
                             QwNcmMetadata *metadata)
{
    size_t position = NCM_HEADER_SIZE;
    size_t key_size;
    size_t metadata_size;
    size_t image_space;
    size_t image_size;
    if (!input || !metadata || size < NCM_HEADER_SIZE + 4u ||
        !valid_ncm(input, size)) return QW_STATUS_ERR_FORMAT;
    key_size = qwmedia_read_u32_le(input + position);
    position += 4u;
    if (!key_size || (key_size & 15u) || key_size > size - position) {
        return QW_STATUS_ERR_FORMAT;
    }
    position += key_size;
    if (size - position < 4u) return QW_STATUS_ERR_FORMAT;
    metadata_size = qwmedia_read_u32_le(input + position);
    position += 4u;
    if (metadata_size > size - position) return QW_STATUS_ERR_FORMAT;
    ncm_decode_metadata(input + position, metadata_size, metadata);
    position += metadata_size;
    if (size - position < 13u) return QW_STATUS_ERR_FORMAT;
    position += 5u;
    image_space = qwmedia_read_u32_le(input + position);
    position += 4u;
    image_size = qwmedia_read_u32_le(input + position);
    position += 4u;
    if (image_space > size - position || image_size > size - position) {
        return QW_STATUS_ERR_FORMAT;
    }
    if (image_size) {
        const uint8_t *cover = input + position;
        if ((image_size >= 8u &&
             memcmp(cover, "\x89PNG\r\n\x1a\n", 8u) == 0) ||
            (image_size >= 3u && cover[0] == 0xffu &&
             cover[1] == 0xd8u && cover[2] == 0xffu)) {
            metadata->cover_data = cover;
            metadata->cover_size = image_size;
        }
    }
    return QW_STATUS_OK;
}
#endif

QW_MEDIA_LOCAL int ncm_decrypt(const uint8_t *input, size_t size,
                       uint8_t **out, size_t *out_size,
                       QwNcmMetadata *metadata,
                       QwConvertReport *report)
{
    uint8_t *key_blob = NULL, *plain_key = NULL, *audio = NULL;
    size_t pos = NCM_HEADER_SIZE, key_len = 0u, meta_len = 0u;
    size_t image_space = 0u, image_size = 0u;
    size_t plain_size = 0u, audio_size = 0u, key_size = 0u;
    uint8_t sbox[256] = {0}, box[256] = {0};
    uint8_t core_key[16] = {0};
    int rc = QW_STATUS_ERR_FORMAT;
    memcpy(core_key, ncm_core_key, sizeof(core_key));
    if (size < 14u || !valid_ncm(input, size)) goto done;
    key_len = qwmedia_read_u32_le(input + pos); pos += 4u;
    if (!key_len || key_len > size - pos || (key_len & 15u)) goto done;
    key_blob = (uint8_t *)malloc(key_len);
    if (!key_blob) { rc = QW_STATUS_ERR_OUT_OF_MEMORY; goto done; }
    for (size_t i = 0; i < key_len; ++i) key_blob[i] = input[pos + i] ^ 0x64u;
    pos += key_len;
    if (!qwmedia_audio_ncm_decrypt_aes_ecb(key_blob, key_len, core_key)) goto done;
    {
        uint8_t pad = key_blob[key_len - 1u];
        if (!pad || pad > 16u || pad > key_len) goto done;
        for (size_t i = 0; i < pad; ++i) if (key_blob[key_len - 1u - i] != pad) goto done;
        plain_size = key_len - pad;
    }
    if (plain_size <= 17u || memcmp(key_blob, "neteasecloudmusic", 17u) != 0) goto done;
    plain_key = key_blob + 17u;
    key_size = plain_size - 17u;
    if (pos + 4u > size) goto done;
    meta_len = qwmedia_read_u32_le(input + pos); pos += 4u;
    if (meta_len > size - pos) goto done;
    if (metadata) ncm_decode_metadata(input + pos, meta_len, metadata);
    pos += meta_len;
    if (size - pos < 5u) goto done;
    pos += 5u;
    if (size - pos < 8u) goto done;
    image_space = qwmedia_read_u32_le(input + pos); pos += 4u;
    image_size = qwmedia_read_u32_le(input + pos); pos += 4u;
    if (image_space > size - pos) goto done;
    if (image_size > size - pos) goto done;
    if (metadata && image_size) {
        const uint8_t *cover = input + pos;
        if ((image_size >= 8u &&
             memcmp(cover, "\x89PNG\r\n\x1a\n", 8u) == 0) ||
            (image_size >= 3u && cover[0] == 0xffu &&
             cover[1] == 0xd8u && cover[2] == 0xffu)) {
            metadata->cover_data = cover;
            metadata->cover_size = image_size;
        }
    }
    pos += image_space;
    audio_size = size - pos;
    if (!audio_size) goto done;
    audio = (uint8_t *)malloc(audio_size);
    if (!audio) { rc = QW_STATUS_ERR_OUT_OF_MEMORY; goto done; }
    for (size_t i = 0; i < 256u; ++i) sbox[i] = (uint8_t)i;
    {
        uint8_t j = 0;
        for (size_t i = 0; i < 256u; ++i) {
            uint8_t tmp;
            j = (uint8_t)(j + sbox[i] + plain_key[i % key_size]);
            tmp = sbox[i]; sbox[i] = sbox[j]; sbox[j] = tmp;
        }
    }
    for (size_t i = 0; i < 256u; ++i)
        box[i] = sbox[(uint8_t)(sbox[i] + sbox[(uint8_t)(i + sbox[i])])];
    for (size_t i = 0; i < audio_size; ++i) audio[i] = input[pos + i] ^ box[(i + 1u) & 255u];
    rc = set_output(audio, audio_size, out, out_size);
    audio = NULL;
    if (rc != QW_STATUS_OK) set_note(report, "NCM output allocation failed");
done:
    if (key_blob) audio_secure_zero(key_blob, key_len);
    if (audio) audio_secure_zero(audio, audio_size);
    audio_secure_zero(sbox, sizeof(sbox));
    audio_secure_zero(box, sizeof(box));
    audio_secure_zero(core_key, sizeof(core_key));
    free(key_blob);
    free(audio);
    if (rc != QW_STATUS_OK && report && !report->note[0]) set_note(report, "NCM structure or encrypted key is invalid");
    return rc;
}
