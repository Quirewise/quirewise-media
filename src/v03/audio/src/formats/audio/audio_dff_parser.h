#ifndef QUIREWISE_MEDIA_AUDIO_DFF_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_DFF_PARSER_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

enum { QWMEDIA_AUDIO_DFF_MAX_CHANNELS = 6u };

typedef enum QwMediaAudioDffCodec {
    QWMEDIA_AUDIO_DFF_CODEC_DSD = 1,
    QWMEDIA_AUDIO_DFF_CODEC_DST = 2
} QwMediaAudioDffCodec;

typedef struct QwMediaAudioDffSource {
    const uint8_t *data;
    size_t size;
    size_t audio_data_offset;
    size_t audio_data_size;
    size_t audio_data_end;
    size_t frame_count;
    size_t frame_data_size;
    uint64_t sample_count;
    uint32_t sample_rate;
    uint32_t channel_ids[QWMEDIA_AUDIO_DFF_MAX_CHANNELS];
    uint32_t channel_mask;
    uint32_t samples_per_frame;
    uint16_t channels;
    uint16_t frame_rate;
    QwMediaAudioDffCodec codec;
    int has_metadata;
} QwMediaAudioDffSource;

typedef struct QwMediaAudioDffFrame {
    const uint8_t *data;
    size_t size;
    size_t next_position;
} QwMediaAudioDffFrame;

int qwmedia_audio_dff_parse(const uint8_t *bytes,
                       size_t size,
                       QwMediaAudioDffSource *source,
                       QwConvertReport *report);

/* Returns 1 with a frame, 0 at end of the DST chunk, or a PAGE error. */
int qwmedia_audio_dff_next_dst_frame(const QwMediaAudioDffSource *source,
                                size_t position,
                                QwMediaAudioDffFrame *frame);

#endif
