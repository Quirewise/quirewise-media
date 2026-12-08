#ifndef QUIREWISE_MEDIA_AUDIO_DTS_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_DTS_PARSER_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioDtsSource {
    const uint8_t *data;
    size_t size;
    size_t frame_data_end;
    uint64_t sample_count;
    uint32_t sample_rate;
    uint16_t channels;
    int little_endian;
    int packed_14bit;
} QwMediaAudioDtsSource;

typedef struct QwMediaAudioDtsFrame {
    const uint8_t *data;
    size_t size;
    size_t next_position;
    uint32_t sample_count;
} QwMediaAudioDtsFrame;

int qwmedia_audio_dts_parse(const uint8_t *bytes,
                       size_t size,
                       QwMediaAudioDtsSource *source,
                       QwConvertReport *report);
int qwmedia_audio_dts_next_frame(const QwMediaAudioDtsSource *source,
                            size_t position,
                            QwMediaAudioDtsFrame *frame);

#endif
