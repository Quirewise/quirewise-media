#ifndef QUIREWISE_MEDIA_AUDIO_WAVE_IMA_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_WAVE_IMA_PARSER_H

#include "quirewise/types/format.h"
#include "audio_wave_chunks.h"

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioWaveImaSource {
    const uint8_t *data;
    size_t size;
    size_t frame_count;
    uint64_t sample_count;
    uint32_t sample_rate;
    uint16_t block_align;
    uint16_t samples_per_block;
    uint16_t channels;
    int has_metadata;
} QwMediaAudioWaveImaSource;

typedef struct QwMediaAudioWaveImaFrame {
    const uint8_t *data;
    size_t size;
    size_t next_frame_index;
    uint32_t sample_count;
} QwMediaAudioWaveImaFrame;

int qwmedia_audio_wave_ima_parse(const uint8_t *bytes,
                            size_t size,
                            QwMediaAudioWaveImaSource *source,
                            QwConvertReport *report);
int qwmedia_audio_wave_ima_parse_chunks(const QwMediaAudioWaveChunks *chunks,
                                  QwMediaAudioWaveImaSource *source,
                                  QwConvertReport *report);
int qwmedia_audio_wave_ima_next_frame(const QwMediaAudioWaveImaSource *source,
                                 size_t frame_index,
                                 QwMediaAudioWaveImaFrame *frame);

#endif
