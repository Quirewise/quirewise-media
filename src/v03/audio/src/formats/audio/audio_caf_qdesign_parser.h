#ifndef QUIREWISE_MEDIA_AUDIO_CAF_QDESIGN_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_CAF_QDESIGN_PARSER_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

typedef enum QwMediaAudioCafQdesignCodec {
    QWMEDIA_AUDIO_CAF_QDESIGN_QDMC = 1,
    QWMEDIA_AUDIO_CAF_QDESIGN_QDM2 = 2
} QwMediaAudioCafQdesignCodec;

typedef struct QwMediaAudioCafQdesignSource {
    const uint8_t *data;
    size_t data_size;
    size_t packet_size;
    size_t packet_count;
    uint64_t sample_count;
    uint32_t sample_rate;
    uint32_t frames_per_packet;
    uint32_t priming_frames;
    uint32_t remainder_frames;
    uint16_t channels;
    QwMediaAudioCafQdesignCodec codec;
    const uint8_t *extradata;
    size_t extradata_size;
    int has_metadata;
} QwMediaAudioCafQdesignSource;

typedef struct QwMediaAudioCafQdesignFrame {
    const uint8_t *data;
    size_t size;
    size_t next_packet_index;
    uint32_t sample_count;
} QwMediaAudioCafQdesignFrame;

int qwmedia_audio_caf_qdesign_parse(const uint8_t *bytes,
                               size_t size,
                               QwMediaAudioCafQdesignSource *source,
                               QwConvertReport *report);
int qwmedia_audio_caf_qdesign_next_frame(const QwMediaAudioCafQdesignSource *source,
                                    size_t packet_index,
                                    QwMediaAudioCafQdesignFrame *frame);

#endif
