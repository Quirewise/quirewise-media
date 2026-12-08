#ifndef QUIREWISE_MEDIA_AUDIO_CAF_AC3_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_CAF_AC3_PARSER_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioCafAc3Source {
    const uint8_t *data;
    size_t data_size;
    const uint8_t *packet_size_table;
    size_t packet_size_table_size;
    size_t packet_count;
    uint64_t sample_count;
    uint32_t sample_rate;
    uint32_t priming_frames;
    uint32_t remainder_frames;
    uint16_t channels;
    const uint8_t *extradata;
    size_t extradata_size;
    int has_metadata;
} QwMediaAudioCafAc3Source;

typedef struct QwMediaAudioCafAc3Frame {
    const uint8_t *data;
    size_t size;
    size_t next_data_offset;
    size_t next_packet_size_offset;
    uint32_t sample_count;
} QwMediaAudioCafAc3Frame;

int qwmedia_audio_caf_ac3_parse(const uint8_t *bytes,
                           size_t size,
                           QwMediaAudioCafAc3Source *source,
                           QwConvertReport *report);
int qwmedia_audio_caf_ac3_next_frame(const QwMediaAudioCafAc3Source *source,
                                size_t packet_index,
                                size_t data_offset,
                                size_t packet_size_offset,
                                QwMediaAudioCafAc3Frame *frame);

#endif
