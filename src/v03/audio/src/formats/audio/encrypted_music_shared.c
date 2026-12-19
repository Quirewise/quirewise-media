/* Shared conversion primitives for the encrypted-music reader. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "quirewise/crypto/crypto.h"
#include "encrypted_music_shared.h"

QW_MEDIA_LOCAL void set_note(QwConvertReport *report, const char *note)
{
    if (report) snprintf(report->note, sizeof(report->note), "%s", note);
}

QW_MEDIA_LOCAL int set_output(uint8_t *data, size_t size, uint8_t **out, size_t *out_size)
{
    if (!out || !out_size) { free(data); return QW_STATUS_ERR_INVALID_ARGUMENT; }
    *out = data;
    *out_size = size;
    return QW_STATUS_OK;
}

QW_MEDIA_LOCAL void audio_secure_zero(void *memory, size_t size)
{
    volatile uint8_t *bytes = (volatile uint8_t *)memory;
    if (!bytes) return;
    while (size > 0u) {
        *bytes++ = 0;
        --size;
    }
}

QW_MEDIA_LOCAL int base64_value(unsigned char ch)
{
    if (ch >= 'A' && ch <= 'Z') return ch - 'A';
    if (ch >= 'a' && ch <= 'z') return ch - 'a' + 26;
    if (ch >= '0' && ch <= '9') return ch - '0' + 52;
    if (ch == '+') return 62;
    if (ch == '/') return 63;
    return -1;
}

QW_MEDIA_LOCAL int base64_decode(const uint8_t *text, size_t size, uint8_t **out, size_t *out_size)
{
    uint8_t *decoded;
    size_t used = 0;
    unsigned acc = 0;
    int bits = 0, padding = 0;
    if (!text || !size || size / 4u + 1u > SIZE_MAX / 3u) return 0;
    decoded = (uint8_t *)malloc((size / 4u + 1u) * 3u);
    if (!decoded) return 0;
    for (size_t i = 0; i < size; ++i) {
        if (text[i] == '=') { padding++; continue; }
        int value = base64_value(text[i]);
        if (value < 0 || padding) { free(decoded); return 0; }
        acc = (acc << 6) | (unsigned)value;
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            decoded[used++] = (uint8_t)(acc >> bits);
            acc &= (1u << bits) - 1u;
        }
    }
    if (padding > 2 || bits == 6 || (padding && (size % 4u)) ||
        (padding == 1 && bits != 2) || (padding == 2 && bits != 4)) {
        free(decoded); return 0;
    }
    *out = decoded; *out_size = used;
    return 1;
}

static int tea_decrypt_block(const uint8_t input[8], const uint8_t key[16],
                             uint8_t output[8])
{
    memcpy(output, input, 8u);
    return qwcrypto_tea64_ecb_decrypt(key, output, 8u) == QW_STATUS_OK;
}

QW_MEDIA_LOCAL int tea_cbc_decrypt(const uint8_t *input, size_t size, const uint8_t key[16],
                           uint8_t **out, size_t *out_size)
{
    uint8_t *plain, iv_prev[8] = {0}, iv_cur[8] = {0};
    size_t body_end, body_start;
    if (!input || size < 16u || (size & 7u)) return 0;
    plain = (uint8_t *)malloc(size);
    if (!plain) return 0;
    for (size_t pos = 0; pos < size; pos += 8u) {
        uint8_t mixed[8], decoded[8], next_iv[8];
        for (size_t j = 0; j < 8u; ++j) mixed[j] = input[pos+j] ^ iv_cur[j];
        if (!tea_decrypt_block(mixed, key, decoded)) {
            audio_secure_zero(mixed, sizeof(mixed));
            audio_secure_zero(decoded, sizeof(decoded));
            audio_secure_zero(next_iv, sizeof(next_iv));
            audio_secure_zero(iv_prev, sizeof(iv_prev));
            audio_secure_zero(iv_cur, sizeof(iv_cur));
            audio_secure_zero(plain, size);
            free(plain);
            return 0;
        }
        memcpy(next_iv, decoded, 8u);
        for (size_t j = 0; j < 8u; ++j) plain[pos+j] = decoded[j] ^ iv_prev[j];
        memcpy(iv_prev, input + pos, 8u);
        memcpy(iv_cur, next_iv, 8u);
        audio_secure_zero(mixed, sizeof(mixed));
        audio_secure_zero(decoded, sizeof(decoded));
        audio_secure_zero(next_iv, sizeof(next_iv));
    }
    body_start = 1u + (plain[0] & 7u) + 2u;
    body_end = size - 7u;
    if (body_start > body_end) {
        audio_secure_zero(iv_prev, sizeof(iv_prev));
        audio_secure_zero(iv_cur, sizeof(iv_cur));
        audio_secure_zero(plain, size);
        free(plain);
        return 0;
    }
    for (size_t i = body_end; i < size; ++i) {
        if (plain[i] != 0) {
            audio_secure_zero(iv_prev, sizeof(iv_prev));
            audio_secure_zero(iv_cur, sizeof(iv_cur));
            audio_secure_zero(plain, size);
            free(plain);
            return 0;
        }
    }
    memmove(plain, plain + body_start, body_end - body_start);
    audio_secure_zero(iv_prev, sizeof(iv_prev));
    audio_secure_zero(iv_cur, sizeof(iv_cur));
    *out = plain; *out_size = body_end - body_start;
    return 1;
}
