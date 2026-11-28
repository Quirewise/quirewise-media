/*
 * The only translation unit that includes the restored v0.3 audio header.
 */

#include <string.h>

#include "quirewise/media/internal/audio.h"

#include "audio_reader.h"

static int qwmedia_audio_reader_format(const char *format) {
    if (format == NULL) {
        return 0;
    }
    if (strcmp(format, "wav") == 0) return QWMEDIA_AUDIO_INPUT_WAV;
    if (strcmp(format, "w64") == 0) return QWMEDIA_AUDIO_INPUT_W64;
    if (strcmp(format, "aiff") == 0 || strcmp(format, "aif") == 0)
        return QWMEDIA_AUDIO_INPUT_AIFF;
    if (strcmp(format, "caf") == 0) return QWMEDIA_AUDIO_INPUT_CAF;
    if (strcmp(format, "dsf") == 0) return QWMEDIA_AUDIO_INPUT_DSF;
    if (strcmp(format, "dff") == 0) return QWMEDIA_AUDIO_INPUT_DFF;
    if (strcmp(format, "dss") == 0) return QWMEDIA_AUDIO_INPUT_DSS;
    if (strcmp(format, "m4a") == 0) return QWMEDIA_AUDIO_INPUT_M4A;
    if (strcmp(format, "mkv") == 0 || strcmp(format, "mka") == 0)
        return QWMEDIA_AUDIO_INPUT_MATROSKA;
    if (strcmp(format, "webm") == 0) return QWMEDIA_AUDIO_INPUT_WEBM;
    if (strcmp(format, "mpc") == 0) return QWMEDIA_AUDIO_INPUT_MPC;
    if (strcmp(format, "wma") == 0) return QWMEDIA_AUDIO_INPUT_WMA;
    if (strcmp(format, "au") == 0) return QWMEDIA_AUDIO_INPUT_AU;
    if (strcmp(format, "aac") == 0) return QWMEDIA_AUDIO_INPUT_AAC;
    if (strcmp(format, "flac") == 0) return QWMEDIA_AUDIO_INPUT_FLAC;
    if (strcmp(format, "mp2") == 0) return QWMEDIA_AUDIO_INPUT_MP2;
    if (strcmp(format, "mp3") == 0) return QWMEDIA_AUDIO_INPUT_MP3;
    if (strcmp(format, "amr") == 0) return QWMEDIA_AUDIO_INPUT_AMR;
    if (strcmp(format, "ac3") == 0) return QWMEDIA_AUDIO_INPUT_AC3;
    if (strcmp(format, "dts") == 0) return QWMEDIA_AUDIO_INPUT_DTS;
    if (strcmp(format, "tta") == 0) return QWMEDIA_AUDIO_INPUT_TTA;
    if (strcmp(format, "tak") == 0) return QWMEDIA_AUDIO_INPUT_TAK;
    if (strcmp(format, "wv") == 0 || strcmp(format, "wavpack") == 0)
        return QWMEDIA_AUDIO_INPUT_WAVPACK;
    if (strcmp(format, "voc") == 0) return QWMEDIA_AUDIO_INPUT_VOC;
    if (strcmp(format, "ape") == 0) return QWMEDIA_AUDIO_INPUT_APE;
    if (strcmp(format, "ogg") == 0 || strcmp(format, "opus") == 0 ||
        strcmp(format, "oga") == 0)
        return QWMEDIA_AUDIO_INPUT_OGG;
    return 0;
}

int qwmedia_audio_reader_info(const void *data, size_t size, const char *format,
                        QwMediaAudioReaderInfo *out_info) {
    QwMediaAudioReader *reader = NULL;
    QwMediaAudioInfo info;
    QwMediaAudioStatus status;
    int input_format;

    if (data == NULL || size == 0u || format == NULL || out_info == NULL) {
        return QWMEDIA_AUDIO_READER_INVALID_ARGUMENT;
    }
    input_format = qwmedia_audio_reader_format(format);
    if (input_format == 0) {
        return QWMEDIA_AUDIO_READER_UNSUPPORTED;
    }
    status = qwmedia_audio_reader_open((const uint8_t *)data, size,
                                  (QwMediaAudioInputFormat)input_format, 0, &reader);
    if (status != QWMEDIA_AUDIO_OK) {
        return (int)status;
    }
    memset(&info, 0, sizeof(info));
    status = qwmedia_audio_reader_get_info(reader, &info);
    if (status == QWMEDIA_AUDIO_OK) {
        out_info->codec_name = qwmedia_audio_codec_name(info.codec);
        out_info->sample_rate = info.sample_rate;
        out_info->channels = info.channels;
        out_info->sample_count = info.sample_count;
    }
    qwmedia_audio_reader_close(reader);
    return (int)status;
}

