#ifndef QUIREWISE_MEDIA_AUDIO_WAVE_G711_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_WAVE_G711_PARSER_H

#include "quirewise/types/format.h"
#include "audio_wave_chunks.h"

#include <stddef.h>
#include <stdint.h>

typedef enum QwMediaAudioWaveG711Codec {
    QWMEDIA_AUDIO_WAVE_G711_ALAW = 1,
    QWMEDIA_AUDIO_WAVE_G711_MULAW = 2
} QwMediaAudioWaveG711Codec;

typedef struct QwMediaAudioWaveG711Source {
    const uint8_t *data;
    size_t size;
    uint64_t sample_count;
    uint32_t sample_rate;
    uint32_t channel_mask;
    uint16_t channels;
    QwMediaAudioWaveG711Codec codec;
    int has_metadata;
} QwMediaAudioWaveG711Source;

int qwmedia_audio_wave_g711_parse(const uint8_t *bytes,
                             size_t size,
                             QwMediaAudioWaveG711Source *source,
                             QwConvertReport *report);
int qwmedia_audio_wave_g711_parse_chunks(const QwMediaAudioWaveChunks *chunks,
                                    QwMediaAudioWaveG711Source *source,
                                    QwConvertReport *report);

#endif
