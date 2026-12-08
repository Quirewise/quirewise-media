#ifndef QUIREWISE_MEDIA_AUDIO_CAF_G711_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_CAF_G711_PARSER_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

typedef enum QwMediaAudioCafG711Codec {
    QWMEDIA_AUDIO_CAF_G711_ALAW = 1,
    QWMEDIA_AUDIO_CAF_G711_MULAW = 2
} QwMediaAudioCafG711Codec;

typedef struct QwMediaAudioCafG711Source {
    const uint8_t *data;
    size_t size;
    uint64_t encoded_frame_count;
    uint64_t sample_count;
    uint32_t sample_rate;
    uint32_t priming_frames;
    uint32_t remainder_frames;
    uint16_t channels;
    QwMediaAudioCafG711Codec codec;
    int has_metadata;
} QwMediaAudioCafG711Source;

int qwmedia_audio_caf_g711_parse(const uint8_t *bytes,
                            size_t size,
                            QwMediaAudioCafG711Source *source,
                            QwConvertReport *report);

#endif
