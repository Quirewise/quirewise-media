#ifndef QUIREWISE_MEDIA_AUDIO_FLAC_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_FLAC_PARSER_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

enum { QWMEDIA_AUDIO_FLAC_STREAMINFO_SIZE = 34u };

typedef struct QwMediaAudioFlacSource {
    const uint8_t *data;
    size_t size;
    size_t first_frame_offset;
    size_t frame_data_end;
    uint64_t sample_count;
    uint64_t stream_sample_count;
    uint32_t sample_rate;
    uint32_t min_block_size;
    uint32_t max_block_size;
    uint16_t channels;
    uint16_t bits_per_sample;
    uint8_t blocking_strategy;
    uint8_t streaminfo[QWMEDIA_AUDIO_FLAC_STREAMINFO_SIZE];
} QwMediaAudioFlacSource;

typedef struct QwMediaAudioFlacFrame {
    const uint8_t *data;
    size_t size;
    size_t next_position;
    uint32_t sample_count;
} QwMediaAudioFlacFrame;

int qwmedia_audio_flac_probe(const uint8_t *bytes, size_t size);
int qwmedia_audio_flac_parse_streaminfo(const uint8_t *bytes,
                                   size_t size,
                                   QwMediaAudioFlacSource *source);
int qwmedia_audio_flac_parse(const uint8_t *bytes,
                        size_t size,
                        QwMediaAudioFlacSource *source,
                        QwConvertReport *report);
int qwmedia_audio_flac_next_frame(const QwMediaAudioFlacSource *source,
                             size_t position,
                             QwMediaAudioFlacFrame *frame);

#endif
