#ifndef QUIREWISE_MEDIA_AUDIO_WAVE_MS_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_WAVE_MS_PARSER_H

#include "quirewise/types/format.h"
#include "audio_wave_chunks.h"

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioWaveMsSource {
    const uint8_t *data;
    size_t size;
    size_t frame_count;
    uint64_t sample_count;
    uint32_t sample_rate;
    uint16_t block_align;
    uint16_t samples_per_block;
    uint16_t coefficient_count;
    /* Borrowed from the input container buffer. */
    const uint8_t *coefficients;
    uint16_t channels;
    int has_standard_coefficients;
    int has_metadata;
} QwMediaAudioWaveMsSource;

typedef struct QwMediaAudioWaveMsFrame {
    const uint8_t *data;
    size_t size;
    size_t next_frame_index;
    uint32_t sample_count;
} QwMediaAudioWaveMsFrame;

int qwmedia_audio_wave_ms_parse(const uint8_t *bytes,
                           size_t size,
                           QwMediaAudioWaveMsSource *source,
                           QwConvertReport *report);
int qwmedia_audio_wave_ms_parse_chunks(const QwMediaAudioWaveChunks *chunks,
                                 QwMediaAudioWaveMsSource *source,
                                 QwConvertReport *report);
int qwmedia_audio_wave_ms_next_frame(const QwMediaAudioWaveMsSource *source,
                                size_t frame_index,
                                QwMediaAudioWaveMsFrame *frame);

#endif
