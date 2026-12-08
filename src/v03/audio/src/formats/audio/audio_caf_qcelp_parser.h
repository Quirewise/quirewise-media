#ifndef QUIREWISE_MEDIA_AUDIO_CAF_QCELP_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_CAF_QCELP_PARSER_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioCafQcelpSource {
    const uint8_t *data;
    size_t data_size;
    const uint8_t *packet_size_table;
    size_t packet_size_table_size;
    size_t fixed_packet_size;
    size_t packet_count;
    uint64_t sample_count;
    uint32_t priming_frames;
    uint32_t remainder_frames;
    const uint8_t *extradata;
    size_t extradata_size;
    int has_metadata;
} QwMediaAudioCafQcelpSource;

typedef struct QwMediaAudioCafQcelpFrame {
    const uint8_t *data;
    size_t size;
    size_t next_data_offset;
    size_t next_packet_size_offset;
    uint32_t sample_count;
} QwMediaAudioCafQcelpFrame;

int qwmedia_audio_caf_qcelp_parse(const uint8_t *bytes,
                             size_t size,
                             QwMediaAudioCafQcelpSource *source,
                             QwConvertReport *report);
int qwmedia_audio_caf_qcelp_next_frame(const QwMediaAudioCafQcelpSource *source,
                                  size_t packet_index,
                                  size_t data_offset,
                                  size_t packet_size_offset,
                                  QwMediaAudioCafQcelpFrame *frame);

#endif
