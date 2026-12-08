#ifndef QUIREWISE_MEDIA_AUDIO_CAF_MACE_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_CAF_MACE_PARSER_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

typedef enum QwMediaAudioCafMaceCodec {
    QWMEDIA_AUDIO_CAF_MACE3 = 1,
    QWMEDIA_AUDIO_CAF_MACE6 = 2
} QwMediaAudioCafMaceCodec;

typedef struct QwMediaAudioCafMaceSource {
    const uint8_t *data;
    size_t data_size;
    size_t packet_size;
    size_t packet_count;
    uint64_t sample_count;
    uint32_t sample_rate;
    uint32_t priming_frames;
    uint32_t remainder_frames;
    uint16_t channels;
    QwMediaAudioCafMaceCodec codec;
    int has_metadata;
} QwMediaAudioCafMaceSource;

typedef struct QwMediaAudioCafMaceFrame {
    const uint8_t *data;
    size_t size;
    size_t next_packet_index;
    uint32_t sample_count;
} QwMediaAudioCafMaceFrame;

int qwmedia_audio_caf_mace_parse(const uint8_t *bytes,
                            size_t size,
                            QwMediaAudioCafMaceSource *source,
                            QwConvertReport *report);
int qwmedia_audio_caf_mace_next_frame(const QwMediaAudioCafMaceSource *source,
                                 size_t packet_index,
                                 QwMediaAudioCafMaceFrame *frame);

#endif
