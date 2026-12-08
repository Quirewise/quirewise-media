#ifndef QUIREWISE_MEDIA_AUDIO_MPEG_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_MPEG_PARSER_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioMpegSource {
    const uint8_t *data;
    size_t size;
    size_t frame_count;
    size_t first_frame_offset;
    size_t frame_data_end;
    uint64_t sample_count;
    uint32_t sample_rate;
    uint32_t bitrate;
    uint16_t channels;
    uint8_t layer;
    uint8_t version_id;
    int has_metadata;
} QwMediaAudioMpegSource;

typedef struct QwMediaAudioMpegFrame {
    const uint8_t *data;
    size_t size;
    size_t next_position;
    uint32_t sample_count;
    uint32_t bitrate;
} QwMediaAudioMpegFrame;

int qwmedia_audio_mpeg_probe(const uint8_t *bytes,
                        size_t size,
                        QwInputFormat input_format);
int qwmedia_audio_mpeg_parse(const uint8_t *bytes,
                        size_t size,
                        QwInputFormat input_format,
                        QwMediaAudioMpegSource *source,
                        QwConvertReport *report);
/* Parses a bounded sequence of raw MPEG audio frames without stream tags. */
int qwmedia_audio_mpeg_parse_frames(const uint8_t *bytes,
                               size_t size,
                               QwInputFormat input_format,
                               QwMediaAudioMpegSource *source,
                               QwConvertReport *report);
/* Parses a bounded sequence of raw MPEG audio frames of the requested layer. */
int qwmedia_audio_mpeg_parse_layer_frames(const uint8_t *bytes,
                                     size_t size,
                                     uint8_t expected_layer,
                                     QwMediaAudioMpegSource *source,
                                     QwConvertReport *report);
int qwmedia_audio_mpeg_next_frame(const QwMediaAudioMpegSource *source,
                             size_t position,
                             QwMediaAudioMpegFrame *frame);

#endif
