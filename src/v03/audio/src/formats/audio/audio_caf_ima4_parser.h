#ifndef QUIREWISE_MEDIA_AUDIO_CAF_IMA4_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_CAF_IMA4_PARSER_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioCafIma4Source {
    const uint8_t *data;
    size_t data_size;
    size_t packet_size;
    size_t packet_count;
    uint64_t sample_count;
    uint32_t sample_rate;
    uint32_t priming_frames;
    uint32_t remainder_frames;
    uint16_t channels;
    int has_metadata;
} QwMediaAudioCafIma4Source;

typedef struct QwMediaAudioCafIma4Frame {
    const uint8_t *data;
    size_t size;
    size_t next_packet_index;
    uint32_t sample_count;
} QwMediaAudioCafIma4Frame;

int qwmedia_audio_caf_ima4_parse(const uint8_t *bytes,
                            size_t size,
                            QwMediaAudioCafIma4Source *source,
                            QwConvertReport *report);
int qwmedia_audio_caf_ima4_next_frame(const QwMediaAudioCafIma4Source *source,
                                 size_t packet_index,
                                 QwMediaAudioCafIma4Frame *frame);

#endif
