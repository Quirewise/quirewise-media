#ifndef QUIREWISE_MEDIA_AUDIO_AIFF_MACE_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_AIFF_MACE_PARSER_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

typedef enum QwMediaAudioAiffMaceCodec {
    QWMEDIA_AUDIO_AIFF_MACE3 = 1,
    QWMEDIA_AUDIO_AIFF_MACE6 = 2
} QwMediaAudioAiffMaceCodec;

typedef struct QwMediaAudioAiffMaceSource {
    const uint8_t *sample_data;
    size_t sample_bytes;
    size_t packet_size;
    size_t packet_count;
    uint64_t sample_count;
    uint32_t sample_rate;
    uint16_t channels;
    QwMediaAudioAiffMaceCodec codec;
    int has_metadata;
} QwMediaAudioAiffMaceSource;

typedef struct QwMediaAudioAiffMaceFrame {
    const uint8_t *data;
    size_t size;
    size_t next_packet_index;
    uint32_t sample_count;
} QwMediaAudioAiffMaceFrame;

int qwmedia_audio_aiff_mace_parse(const uint8_t *bytes,
                             size_t size,
                             QwMediaAudioAiffMaceSource *source,
                             QwConvertReport *report);
int qwmedia_audio_aiff_mace_next_frame(const QwMediaAudioAiffMaceSource *source,
                                  size_t packet_index,
                                  QwMediaAudioAiffMaceFrame *frame);

#endif
