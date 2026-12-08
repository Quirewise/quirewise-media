#ifndef QUIREWISE_MEDIA_AUDIO_DSS_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_DSS_PARSER_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

enum {
    QWMEDIA_AUDIO_DSS_BLOCK_SIZE = 512u,
    QWMEDIA_AUDIO_DSS_BLOCK_HEADER_SIZE = 6u,
    QWMEDIA_AUDIO_DSS_BLOCK_PAYLOAD_SIZE =
        QWMEDIA_AUDIO_DSS_BLOCK_SIZE - QWMEDIA_AUDIO_DSS_BLOCK_HEADER_SIZE,
    QWMEDIA_AUDIO_DSS_SP_PACKET_SIZE = 42u
};

typedef enum QwMediaAudioDssCodec {
    QWMEDIA_AUDIO_DSS_CODEC_SP = 1,
    QWMEDIA_AUDIO_DSS_CODEC_G723_1 = 2
} QwMediaAudioDssCodec;

typedef struct QwMediaAudioDssSource {
    const uint8_t *data;
    size_t size;
    size_t audio_data_offset;
    size_t audio_data_size;
    size_t block_count;
    size_t payload_size;
    size_t frame_count;
    uint64_t sample_count;
    uint32_t sample_rate;
    uint32_t samples_per_frame;
    QwMediaAudioDssCodec codec;
    uint16_t channels;
    int has_metadata;
} QwMediaAudioDssSource;

typedef struct QwMediaAudioDssFrame {
    size_t size;
    size_t next_position;
} QwMediaAudioDssFrame;

int qwmedia_audio_dss_parse(const uint8_t *bytes,
                       size_t size,
                       QwMediaAudioDssSource *source,
                       QwConvertReport *report);

/* Read the logical audio payload while skipping each six-byte block header. */
int qwmedia_audio_dss_payload_read(const QwMediaAudioDssSource *source,
                              size_t position,
                              uint8_t *output,
                              size_t size);

/* Returns 1 with a complete G.723.1 frame, 0 at EOF or on a short final frame,
 * or a PAGE error for malformed framing. */
int qwmedia_audio_dss_next_g723_frame(const QwMediaAudioDssSource *source,
                                 size_t position,
                                 QwMediaAudioDssFrame *frame);

#endif
