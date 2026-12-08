#ifndef QUIREWISE_MEDIA_AUDIO_ADTS_FRAME_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_ADTS_FRAME_PARSER_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

enum { QWMEDIA_AUDIO_ADTS_MAX_RAW_DATA_BLOCKS = 4u };

typedef struct QwMediaAudioAdtsRawDataBlock {
    const uint8_t *data;
    size_t size;
} QwMediaAudioAdtsRawDataBlock;

typedef struct QwMediaAudioAdtsFrame {
    size_t next_position;
    size_t raw_data_block_count;
    QwMediaAudioAdtsRawDataBlock raw_data_blocks[
        QWMEDIA_AUDIO_ADTS_MAX_RAW_DATA_BLOCKS];
    uint32_t sample_count;
    uint32_t sample_rate;
    uint16_t channels;
    uint8_t audio_object_type;
    uint8_t sampling_frequency_index;
    uint8_t channel_configuration;
} QwMediaAudioAdtsFrame;

int qwmedia_audio_adts_frame_parse_header(const uint8_t *data,
                                     size_t frame_data_end,
                                     size_t position,
                                     QwMediaAudioAdtsFrame *frame);

#endif
