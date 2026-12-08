#include "quirewise/media/internal/audio.h"

#include "audio_custom_input.h"
#include "audio_matroska_additions_parser.h"
#include "quirewise/types/status.h"
#include "quirewise/types/format.h"

#include <stdlib.h>
#include <string.h>

struct QwMediaAudioReader {
    QwMediaAudioCustomInput input;
    QwMediaAudioInfo info;
    QwMediaAudioBlockAddition block_additions[QWMEDIA_AUDIO_MATROSKA_MAX_BLOCK_ADDITIONS];
};

static int audio_input_format_map(QwMediaAudioInputFormat input_format,
                                  QwInputFormat *out_format)
{
    if (!out_format) return 0;
    switch (input_format) {
    case QWMEDIA_AUDIO_INPUT_WAV: *out_format = QW_FORMAT_WAV; return 1;
    case QWMEDIA_AUDIO_INPUT_W64: *out_format = QW_FORMAT_W64; return 1;
    case QWMEDIA_AUDIO_INPUT_AIFF: *out_format = QW_FORMAT_AIFF; return 1;
    case QWMEDIA_AUDIO_INPUT_CAF: *out_format = QW_FORMAT_CAF; return 1;
    case QWMEDIA_AUDIO_INPUT_DSF: *out_format = QW_FORMAT_DSF; return 1;
    case QWMEDIA_AUDIO_INPUT_DFF: *out_format = QW_FORMAT_DFF; return 1;
    case QWMEDIA_AUDIO_INPUT_DSS: *out_format = QW_FORMAT_DSS; return 1;
    case QWMEDIA_AUDIO_INPUT_M4A: *out_format = QW_FORMAT_M4A; return 1;
    case QWMEDIA_AUDIO_INPUT_MATROSKA: *out_format = QW_FORMAT_MATROSKA; return 1;
    case QWMEDIA_AUDIO_INPUT_WEBM: *out_format = QW_FORMAT_WEBM; return 1;
    case QWMEDIA_AUDIO_INPUT_MPC: *out_format = QW_FORMAT_MPC; return 1;
    case QWMEDIA_AUDIO_INPUT_WMA: *out_format = QW_FORMAT_WMA; return 1;
    case QWMEDIA_AUDIO_INPUT_AU: *out_format = QW_FORMAT_AU; return 1;
    case QWMEDIA_AUDIO_INPUT_AAC: *out_format = QW_FORMAT_AAC; return 1;
    case QWMEDIA_AUDIO_INPUT_FLAC: *out_format = QW_FORMAT_FLAC; return 1;
    case QWMEDIA_AUDIO_INPUT_MP2: *out_format = QW_FORMAT_MP2; return 1;
    case QWMEDIA_AUDIO_INPUT_MP3: *out_format = QW_FORMAT_MP3; return 1;
    case QWMEDIA_AUDIO_INPUT_AMR: *out_format = QW_FORMAT_AMR; return 1;
    case QWMEDIA_AUDIO_INPUT_AC3: *out_format = QW_FORMAT_AC3; return 1;
    case QWMEDIA_AUDIO_INPUT_DTS: *out_format = QW_FORMAT_DTS; return 1;
    case QWMEDIA_AUDIO_INPUT_TTA: *out_format = QW_FORMAT_TTA; return 1;
    case QWMEDIA_AUDIO_INPUT_TAK: *out_format = QW_FORMAT_TAK; return 1;
    case QWMEDIA_AUDIO_INPUT_WAVPACK: *out_format = QW_FORMAT_WAVPACK; return 1;
    case QWMEDIA_AUDIO_INPUT_VOC: *out_format = QW_FORMAT_VOC; return 1;
    case QWMEDIA_AUDIO_INPUT_APE: *out_format = QW_FORMAT_APE; return 1;
    case QWMEDIA_AUDIO_INPUT_OGG: *out_format = QW_FORMAT_OGG; return 1;
    default: return 0;
    }
}

static QwMediaAudioCodec audio_matroska_codec_map(QwMediaAudioMatroskaCodec codec)
{
    switch (codec) {
    case QWMEDIA_AUDIO_MATROSKA_CODEC_AAC: return QWMEDIA_AUDIO_CODEC_AAC;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_OPUS: return QWMEDIA_AUDIO_CODEC_OPUS;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_VORBIS: return QWMEDIA_AUDIO_CODEC_VORBIS;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_FLAC: return QWMEDIA_AUDIO_CODEC_FLAC;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_ALAC: return QWMEDIA_AUDIO_CODEC_ALAC;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_MP1: return QWMEDIA_AUDIO_CODEC_MP1;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_MP2: return QWMEDIA_AUDIO_CODEC_MP2;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_MP3: return QWMEDIA_AUDIO_CODEC_MP3;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_AC3: return QWMEDIA_AUDIO_CODEC_AC3;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_MLP: return QWMEDIA_AUDIO_CODEC_MLP;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_TRUEHD: return QWMEDIA_AUDIO_CODEC_TRUEHD;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_EAC3: return QWMEDIA_AUDIO_CODEC_EAC3;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_DTS: return QWMEDIA_AUDIO_CODEC_DTS;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_TTA: return QWMEDIA_AUDIO_CODEC_TTA;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_U8: return QWMEDIA_AUDIO_CODEC_PCM_U8;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_S8: return QWMEDIA_AUDIO_CODEC_PCM_S8;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_S16LE: return QWMEDIA_AUDIO_CODEC_PCM_S16LE;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_S16BE: return QWMEDIA_AUDIO_CODEC_PCM_S16BE;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_S24LE: return QWMEDIA_AUDIO_CODEC_PCM_S24LE;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_S24BE: return QWMEDIA_AUDIO_CODEC_PCM_S24BE;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_S32LE: return QWMEDIA_AUDIO_CODEC_PCM_S32LE;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_S32BE: return QWMEDIA_AUDIO_CODEC_PCM_S32BE;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_F32LE: return QWMEDIA_AUDIO_CODEC_PCM_F32LE;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_F32BE: return QWMEDIA_AUDIO_CODEC_PCM_F32BE;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_F64LE: return QWMEDIA_AUDIO_CODEC_PCM_F64LE;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_F64BE: return QWMEDIA_AUDIO_CODEC_PCM_F64BE;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_ALAW: return QWMEDIA_AUDIO_CODEC_PCM_ALAW;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_MULAW: return QWMEDIA_AUDIO_CODEC_PCM_MULAW;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_ATRAC1: return QWMEDIA_AUDIO_CODEC_ATRAC1;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_QDMC: return QWMEDIA_AUDIO_CODEC_QDMC;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_QDM2: return QWMEDIA_AUDIO_CODEC_QDM2;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_ADPCM_MS: return QWMEDIA_AUDIO_CODEC_MS_ADPCM;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_ADPCM_IMA_WAV:
        return QWMEDIA_AUDIO_CODEC_IMA_ADPCM;
    case QWMEDIA_AUDIO_MATROSKA_CODEC_WAVPACK: return QWMEDIA_AUDIO_CODEC_WAVPACK;
    default: return QWMEDIA_AUDIO_CODEC_MATROSKA_AUDIO;
    }
}

static QwMediaAudioCodec audio_codec_map(const QwMediaAudioCustomInput *input)
{
    switch (input->kind) {
    case QWMEDIA_AUDIO_CUSTOM_INPUT_PCM: return QWMEDIA_AUDIO_CODEC_PCM;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_AU_ULAW:
    case QWMEDIA_AUDIO_CUSTOM_INPUT_VOC_MULAW:
    case QWMEDIA_AUDIO_CUSTOM_INPUT_WAVE_MULAW:
    case QWMEDIA_AUDIO_CUSTOM_INPUT_AIFF_MULAW: return QWMEDIA_AUDIO_CODEC_MULAW;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_AU_ALAW:
    case QWMEDIA_AUDIO_CUSTOM_INPUT_VOC_ALAW:
    case QWMEDIA_AUDIO_CUSTOM_INPUT_WAVE_ALAW:
    case QWMEDIA_AUDIO_CUSTOM_INPUT_AIFF_ALAW: return QWMEDIA_AUDIO_CODEC_ALAW;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_AU_ADPCM:
    case QWMEDIA_AUDIO_CUSTOM_INPUT_VOC_ADPCM_SBPRO_4:
    case QWMEDIA_AUDIO_CUSTOM_INPUT_VOC_ADPCM_SBPRO_3:
    case QWMEDIA_AUDIO_CUSTOM_INPUT_VOC_ADPCM_SBPRO_2:
    case QWMEDIA_AUDIO_CUSTOM_INPUT_VOC_ADPCM_CT: return QWMEDIA_AUDIO_CODEC_ADPCM;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_AAC_ADTS:
    case QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_AAC: return QWMEDIA_AUDIO_CODEC_AAC;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_FLAC: return QWMEDIA_AUDIO_CODEC_FLAC;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_OGG_FLAC: return QWMEDIA_AUDIO_CODEC_OGG_FLAC;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_MP2: return QWMEDIA_AUDIO_CODEC_MP2;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_MP3:
    case QWMEDIA_AUDIO_CUSTOM_INPUT_WAVE_MP3: return QWMEDIA_AUDIO_CODEC_MP3;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_WAVE_MPEG1: return QWMEDIA_AUDIO_CODEC_MPEG_AUDIO;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_AMR_NB:
    case QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_AMR: return QWMEDIA_AUDIO_CODEC_AMR_NB;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_AMR_WB: return QWMEDIA_AUDIO_CODEC_AMR_WB;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_AC3:
    case QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_AC3: return QWMEDIA_AUDIO_CODEC_AC3;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_EAC3: return QWMEDIA_AUDIO_CODEC_EAC3;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_DTS:
    case QWMEDIA_AUDIO_CUSTOM_INPUT_WAVE_DTS: return QWMEDIA_AUDIO_CODEC_DTS;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_TTA: return QWMEDIA_AUDIO_CODEC_TTA;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_TAK: return QWMEDIA_AUDIO_CODEC_TAK;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_WAVPACK: return QWMEDIA_AUDIO_CODEC_WAVPACK;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_VOC_U8:
    case QWMEDIA_AUDIO_CUSTOM_INPUT_VOC_S16LE: return QWMEDIA_AUDIO_CODEC_PCM;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_APE: return QWMEDIA_AUDIO_CODEC_APE;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_OGG_OPUS: return QWMEDIA_AUDIO_CODEC_OPUS;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_OGG_SPEEX: return QWMEDIA_AUDIO_CODEC_SPEEX;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_OGG_VORBIS: return QWMEDIA_AUDIO_CODEC_VORBIS;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_WAVE_IMA: return QWMEDIA_AUDIO_CODEC_IMA_ADPCM;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_WAVE_MS_ADPCM:
    case QWMEDIA_AUDIO_CUSTOM_INPUT_WAVE_MS_ADPCM_CUSTOM_COEFFICIENTS:
        return QWMEDIA_AUDIO_CODEC_MS_ADPCM;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_AIFF_IMA4:
    case QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_IMA4: return QWMEDIA_AUDIO_CODEC_IMA4;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_AIFF_MACE:
    case QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_MACE: return QWMEDIA_AUDIO_CODEC_MACE;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_DSF: return QWMEDIA_AUDIO_CODEC_DSD;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_DFF:
        return input->dff.codec == QWMEDIA_AUDIO_DFF_CODEC_DST
            ? QWMEDIA_AUDIO_CODEC_DST : QWMEDIA_AUDIO_CODEC_DSD;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_DSS: return QWMEDIA_AUDIO_CODEC_DSS;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_MP4:
        return input->mp4.codec == QWMEDIA_AUDIO_MP4_CODEC_ALAC
            ? QWMEDIA_AUDIO_CODEC_ALAC : QWMEDIA_AUDIO_CODEC_AAC;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_ALAC: return QWMEDIA_AUDIO_CODEC_ALAC;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_MATROSKA:
        return audio_matroska_codec_map(input->matroska.codec);
    case QWMEDIA_AUDIO_CUSTOM_INPUT_MPC: return QWMEDIA_AUDIO_CODEC_MPC;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_ASF_WMA: return QWMEDIA_AUDIO_CODEC_WMA;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_AIFF_CODEC: return QWMEDIA_AUDIO_CODEC_AIFF_AUDIO;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_MPEG: return QWMEDIA_AUDIO_CODEC_MPEG_AUDIO;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_GSM:
    case QWMEDIA_AUDIO_CUSTOM_INPUT_WAVE_GSM_MS: return QWMEDIA_AUDIO_CODEC_GSM;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_QDESIGN: return QWMEDIA_AUDIO_CODEC_QDESIGN;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_QCELP: return QWMEDIA_AUDIO_CODEC_QCELP;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_ILBC: return QWMEDIA_AUDIO_CODEC_ILBC;
    case QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_G711:
        return input->caf_g711.codec == QWMEDIA_AUDIO_CAF_G711_ALAW
            ? QWMEDIA_AUDIO_CODEC_ALAW : QWMEDIA_AUDIO_CODEC_MULAW;
    default: return QWMEDIA_AUDIO_CODEC_UNKNOWN;
    }
}

static QwMediaAudioStatus audio_status_map(int rc)
{
    switch (rc) {
    case QW_STATUS_OK: return QWMEDIA_AUDIO_OK;
    case QW_STATUS_ERR_INVALID_ARGUMENT: return QWMEDIA_AUDIO_INVALID_ARGUMENT;
    case QW_STATUS_ERR_OUT_OF_MEMORY: return QWMEDIA_AUDIO_OUT_OF_MEMORY;
    case QW_STATUS_ERR_FORMAT: return QWMEDIA_AUDIO_FORMAT_ERROR;
    case QW_STATUS_ERR_UNSUPPORTED: return QWMEDIA_AUDIO_UNSUPPORTED;
    case QW_STATUS_ERR_RESOURCE_LIMIT: return QWMEDIA_AUDIO_RESOURCE_LIMIT;
    default: return QWMEDIA_AUDIO_INTERNAL_ERROR;
    }
}

QwMediaAudioStatus qwmedia_audio_reader_open(const uint8_t *data,
                                   size_t size,
                                   QwMediaAudioInputFormat input_format,
                                   size_t requested_track,
                                   QwMediaAudioReader **out_reader)
{
    QwMediaAudioReader *reader;
    QwInputFormat internal_format;
    int rc;

    if (out_reader) *out_reader = NULL;
    if (!data || !size || !out_reader ||
        !audio_input_format_map(input_format, &internal_format)) {
        return QWMEDIA_AUDIO_INVALID_ARGUMENT;
    }

    reader = (QwMediaAudioReader *)calloc(1u, sizeof(*reader));
    if (!reader) return QWMEDIA_AUDIO_OUT_OF_MEMORY;
    rc = qwmedia_audio_custom_input_parse(data, size, internal_format,
                                     requested_track, &reader->input);
    if (rc != 1) {
        qwmedia_audio_custom_input_dispose(&reader->input);
        free(reader);
        return audio_status_map(rc);
    }

    reader->info.input_format = input_format;
    reader->info.codec = audio_codec_map(&reader->input);
    reader->info.sample_rate = reader->input.sample_rate;
    reader->info.channels = reader->input.channels;
    reader->info.channel_mask = reader->input.channel_mask;
    reader->info.sample_count = reader->input.sample_count;
    reader->info.has_metadata = (uint8_t)(reader->input.has_metadata != 0);
    *out_reader = reader;
    return QWMEDIA_AUDIO_OK;
}

QwMediaAudioStatus qwmedia_audio_reader_get_info(const QwMediaAudioReader *reader,
                                       QwMediaAudioInfo *out_info)
{
    if (!reader || !out_info) return QWMEDIA_AUDIO_INVALID_ARGUMENT;
    *out_info = reader->info;
    return QWMEDIA_AUDIO_OK;
}

QwMediaAudioStatus qwmedia_audio_reader_next_packet(QwMediaAudioReader *reader,
                                          QwMediaAudioPacket *out_packet)
{
    QwMediaAudioCustomPacket packet;
    const QwMediaAudioMatroskaBlockAdditions *additions;
    size_t i;
    int rc;

    if (!reader || !out_packet) return QWMEDIA_AUDIO_INVALID_ARGUMENT;
    memset(out_packet, 0, sizeof(*out_packet));
    rc = qwmedia_audio_custom_input_next_packet(&reader->input, &packet);
    if (rc <= 0) return rc == 0 ? QWMEDIA_AUDIO_END : audio_status_map(rc);

    out_packet->data = packet.data;
    out_packet->size = packet.size;
    out_packet->pts = packet.pts;
    out_packet->duration = packet.duration;
    out_packet->discard_padding_ns = packet.discard_padding_ns;
    memcpy(out_packet->decoder_header, packet.decoder_header,
           sizeof(out_packet->decoder_header));
    out_packet->decoder_header_size = packet.decoder_header_size;
    out_packet->no_pts = packet.no_pts;

    additions = packet.block_additions;
    if (additions) {
        out_packet->block_addition_count = additions->count;
        if (out_packet->block_addition_count >
            QWMEDIA_AUDIO_MATROSKA_MAX_BLOCK_ADDITIONS) {
            out_packet->block_addition_count =
                QWMEDIA_AUDIO_MATROSKA_MAX_BLOCK_ADDITIONS;
        }
        for (i = 0u; i < out_packet->block_addition_count; ++i) {
            reader->block_additions[i].data = additions->items[i].data;
            reader->block_additions[i].size = additions->items[i].size;
            reader->block_additions[i].id = additions->items[i].id;
        }
        out_packet->block_additions = reader->block_additions;
    }
    return QWMEDIA_AUDIO_OK;
}

void qwmedia_audio_reader_close(QwMediaAudioReader *reader)
{
    if (!reader) return;
    qwmedia_audio_custom_input_dispose(&reader->input);
    free(reader);
}

const char *qwmedia_audio_codec_name(QwMediaAudioCodec codec)
{
    static const char *const names[] = {
        [QWMEDIA_AUDIO_CODEC_UNKNOWN] = "unknown",
        [QWMEDIA_AUDIO_CODEC_PCM] = "pcm",
        [QWMEDIA_AUDIO_CODEC_ALAW] = "alaw",
        [QWMEDIA_AUDIO_CODEC_MULAW] = "mulaw",
        [QWMEDIA_AUDIO_CODEC_ADPCM] = "adpcm",
        [QWMEDIA_AUDIO_CODEC_AAC] = "aac",
        [QWMEDIA_AUDIO_CODEC_FLAC] = "flac",
        [QWMEDIA_AUDIO_CODEC_MP1] = "mp1",
        [QWMEDIA_AUDIO_CODEC_MP2] = "mp2",
        [QWMEDIA_AUDIO_CODEC_MP3] = "mp3",
        [QWMEDIA_AUDIO_CODEC_AMR_NB] = "amr-nb",
        [QWMEDIA_AUDIO_CODEC_AMR_WB] = "amr-wb",
        [QWMEDIA_AUDIO_CODEC_AC3] = "ac3",
        [QWMEDIA_AUDIO_CODEC_MLP] = "mlp",
        [QWMEDIA_AUDIO_CODEC_TRUEHD] = "truehd",
        [QWMEDIA_AUDIO_CODEC_EAC3] = "eac3",
        [QWMEDIA_AUDIO_CODEC_DTS] = "dts",
        [QWMEDIA_AUDIO_CODEC_TTA] = "tta",
        [QWMEDIA_AUDIO_CODEC_TAK] = "tak",
        [QWMEDIA_AUDIO_CODEC_WAVPACK] = "wavpack",
        [QWMEDIA_AUDIO_CODEC_APE] = "ape",
        [QWMEDIA_AUDIO_CODEC_OPUS] = "opus",
        [QWMEDIA_AUDIO_CODEC_OGG_FLAC] = "ogg-flac",
        [QWMEDIA_AUDIO_CODEC_SPEEX] = "speex",
        [QWMEDIA_AUDIO_CODEC_VORBIS] = "vorbis",
        [QWMEDIA_AUDIO_CODEC_IMA_ADPCM] = "ima-adpcm",
        [QWMEDIA_AUDIO_CODEC_MS_ADPCM] = "ms-adpcm",
        [QWMEDIA_AUDIO_CODEC_PCM_U8] = "pcm-u8",
        [QWMEDIA_AUDIO_CODEC_PCM_S8] = "pcm-s8",
        [QWMEDIA_AUDIO_CODEC_PCM_S16LE] = "pcm-s16le",
        [QWMEDIA_AUDIO_CODEC_PCM_S16BE] = "pcm-s16be",
        [QWMEDIA_AUDIO_CODEC_PCM_S24LE] = "pcm-s24le",
        [QWMEDIA_AUDIO_CODEC_PCM_S24BE] = "pcm-s24be",
        [QWMEDIA_AUDIO_CODEC_PCM_S32LE] = "pcm-s32le",
        [QWMEDIA_AUDIO_CODEC_PCM_S32BE] = "pcm-s32be",
        [QWMEDIA_AUDIO_CODEC_PCM_F32LE] = "pcm-f32le",
        [QWMEDIA_AUDIO_CODEC_PCM_F32BE] = "pcm-f32be",
        [QWMEDIA_AUDIO_CODEC_PCM_F64LE] = "pcm-f64le",
        [QWMEDIA_AUDIO_CODEC_PCM_F64BE] = "pcm-f64be",
        [QWMEDIA_AUDIO_CODEC_PCM_ALAW] = "pcm-alaw",
        [QWMEDIA_AUDIO_CODEC_PCM_MULAW] = "pcm-mulaw",
        [QWMEDIA_AUDIO_CODEC_IMA4] = "ima4",
        [QWMEDIA_AUDIO_CODEC_MACE] = "mace",
        [QWMEDIA_AUDIO_CODEC_DSD] = "dsd",
        [QWMEDIA_AUDIO_CODEC_DST] = "dst",
        [QWMEDIA_AUDIO_CODEC_DSS] = "dss",
        [QWMEDIA_AUDIO_CODEC_MP4_AUDIO] = "mp4-audio",
        [QWMEDIA_AUDIO_CODEC_ALAC] = "alac",
        [QWMEDIA_AUDIO_CODEC_MATROSKA_AUDIO] = "matroska-audio",
        [QWMEDIA_AUDIO_CODEC_MPC] = "mpc",
        [QWMEDIA_AUDIO_CODEC_WMA] = "wma",
        [QWMEDIA_AUDIO_CODEC_MPEG_AUDIO] = "mpeg-audio",
        [QWMEDIA_AUDIO_CODEC_GSM] = "gsm",
        [QWMEDIA_AUDIO_CODEC_ATRAC1] = "atrac1",
        [QWMEDIA_AUDIO_CODEC_AIFF_AUDIO] = "aiff-audio",
        [QWMEDIA_AUDIO_CODEC_QDESIGN] = "qdesign",
        [QWMEDIA_AUDIO_CODEC_QDMC] = "qdmc",
        [QWMEDIA_AUDIO_CODEC_QDM2] = "qdm2",
        [QWMEDIA_AUDIO_CODEC_QCELP] = "qcelp",
        [QWMEDIA_AUDIO_CODEC_ILBC] = "ilbc"
    };
    if ((unsigned)codec >= sizeof(names) / sizeof(names[0])) return "unknown";
    return names[(unsigned)codec];
}
