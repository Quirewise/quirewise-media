#ifndef QUIREWISE_MEDIA_AUDIO_AIFF_G711_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_AIFF_G711_PARSER_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

typedef enum QwMediaAudioAiffG711Codec {
    QWMEDIA_AUDIO_AIFF_G711_ALAW = 1,
    QWMEDIA_AUDIO_AIFF_G711_MULAW = 2
} QwMediaAudioAiffG711Codec;

typedef struct QwMediaAudioAiffG711Source {
    const uint8_t *data;
    size_t size;
    uint64_t sample_count;
    uint32_t sample_rate;
    uint16_t channels;
    QwMediaAudioAiffG711Codec codec;
    int has_metadata;
} QwMediaAudioAiffG711Source;

int qwmedia_audio_aiff_g711_parse(const uint8_t *bytes,
                             size_t size,
                             QwMediaAudioAiffG711Source *source,
                             QwConvertReport *report);

#endif
