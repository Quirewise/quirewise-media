#ifndef QUIREWISE_MEDIA_AUDIO_WAVPACK_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_WAVPACK_PARSER_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioWavpackSource {
    const uint8_t *data;
    size_t size;
    size_t first_frame_offset;
    size_t frame_data_end;
    uint64_t sample_count;
    uint32_t declared_total_samples;
    uint32_t sample_rate;
    uint16_t channels;
    uint16_t bits_per_sample;
    uint8_t is_dsd;
    uint8_t version[2];
} QwMediaAudioWavpackSource;

typedef struct QwMediaAudioWavpackFrame {
    const uint8_t *data;
    size_t size;
    size_t next_position;
    uint32_t sample_count;
    uint32_t block_index;
} QwMediaAudioWavpackFrame;

enum {
    QWMEDIA_AUDIO_WAVPACK_MAX_CHANNELS = 64u
};

int qwmedia_audio_wavpack_parse(const uint8_t *bytes,
                           size_t size,
                           QwMediaAudioWavpackSource *source,
                           QwConvertReport *report);
int qwmedia_audio_wavpack_next_frame(const QwMediaAudioWavpackSource *source,
                                size_t position,
                                QwMediaAudioWavpackFrame *frame);

#endif
