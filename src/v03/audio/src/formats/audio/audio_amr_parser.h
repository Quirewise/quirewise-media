#ifndef QUIREWISE_MEDIA_AUDIO_AMR_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_AMR_PARSER_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioAmrSource {
    const uint8_t *data;
    size_t size;
    size_t first_frame_offset;
    size_t frame_data_end;
    uint64_t sample_count;
    uint32_t sample_rate;
    uint16_t channels;
    int wideband;
} QwMediaAudioAmrSource;

typedef struct QwMediaAudioAmrFrame {
    const uint8_t *data;
    size_t size;
    size_t next_position;
    uint32_t sample_count;
} QwMediaAudioAmrFrame;

int qwmedia_audio_amr_probe(const uint8_t *bytes, size_t size);
int qwmedia_audio_amr_parse(const uint8_t *bytes,
                       size_t size,
                       QwMediaAudioAmrSource *source,
                       QwConvertReport *report);
int qwmedia_audio_amr_next_frame(const QwMediaAudioAmrSource *source,
                            size_t position,
                            QwMediaAudioAmrFrame *frame);

#endif
