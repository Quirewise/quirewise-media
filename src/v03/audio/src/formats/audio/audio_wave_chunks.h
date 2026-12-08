#ifndef QUIREWISE_MEDIA_AUDIO_WAVE_CHUNKS_H
#define QUIREWISE_MEDIA_AUDIO_WAVE_CHUNKS_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioWaveChunks {
    const uint8_t *format;
    size_t format_size;
    const uint8_t *data;
    size_t data_size;
    const uint8_t *fact;
    size_t fact_size;
    uint64_t fact_sample_count;
    int little_endian;
    int has_duplicate_fact;
    int has_fact_sample_count;
    int fact_sample_count_unknown;
    int has_metadata;
} QwMediaAudioWaveChunks;

int qwmedia_audio_wave_parse_chunks(const uint8_t *bytes,
                               size_t size,
                               QwMediaAudioWaveChunks *chunks,
                               QwConvertReport *report);

uint64_t qwmedia_audio_wave_fact_sample_count(const QwMediaAudioWaveChunks *chunks);

int qwmedia_audio_wave64_parse_chunks(const uint8_t *bytes,
                                 size_t size,
                                 QwMediaAudioWaveChunks *chunks,
                                 QwConvertReport *report);

#endif
