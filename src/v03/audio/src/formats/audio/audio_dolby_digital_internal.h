#ifndef QUIREWISE_MEDIA_AUDIO_DOLBY_DIGITAL_INTERNAL_H
#define QUIREWISE_MEDIA_AUDIO_DOLBY_DIGITAL_INTERNAL_H

#include "audio_dolby_digital_parser.h"

typedef struct QwMediaAudioDolbyDigitalFrameHeader {
    uint32_t frame_size;
    uint32_t sample_rate;
    uint32_t sample_count;
    uint16_t channels;
    QwMediaAudioDolbyDigitalCodec codec;
    uint8_t frame_type;
    uint8_t substream_id;
} QwMediaAudioDolbyDigitalFrameHeader;

int qwmedia_audio_dolby_digital_read_bits(const uint8_t *bytes,
                                     size_t size,
                                     size_t *bit_position,
                                     unsigned bit_count,
                                     uint32_t *value);
int qwmedia_audio_dolby_digital_parse_frame_header(
    const uint8_t *bytes,
    size_t size,
    QwMediaAudioDolbyDigitalFrameHeader *header);
uint32_t qwmedia_audio_dolby_digital_sample_rate(uint32_t sample_rate_code);
uint16_t qwmedia_audio_dolby_digital_channel_count(uint32_t channel_mode,
                                              uint32_t lfe_on);

int qwmedia_audio_ac3_parse_frame_header(
    const uint8_t *bytes,
    size_t size,
    uint32_t bitstream_id,
    QwMediaAudioDolbyDigitalFrameHeader *header);
int qwmedia_audio_eac3_parse_frame_header(
    const uint8_t *bytes,
    size_t size,
    uint32_t bitstream_id,
    QwMediaAudioDolbyDigitalFrameHeader *header);

#endif
