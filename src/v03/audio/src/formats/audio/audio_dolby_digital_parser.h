#ifndef QUIREWISE_MEDIA_AUDIO_DOLBY_DIGITAL_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_DOLBY_DIGITAL_PARSER_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

typedef enum QwMediaAudioDolbyDigitalCodec {
    QWMEDIA_AUDIO_DOLBY_DIGITAL_CODEC_AC3 = 1,
    QWMEDIA_AUDIO_DOLBY_DIGITAL_CODEC_EAC3 = 2
} QwMediaAudioDolbyDigitalCodec;

typedef struct QwMediaAudioDolbyDigitalSource {
    const uint8_t *data;
    size_t size;
    size_t frame_data_end;
    uint64_t sample_count;
    uint32_t sample_rate;
    uint16_t channels;
    QwMediaAudioDolbyDigitalCodec codec;
    uint8_t substream_id;
} QwMediaAudioDolbyDigitalSource;

typedef struct QwMediaAudioDolbyDigitalFrame {
    const uint8_t *data;
    size_t size;
    size_t next_position;
    uint32_t sample_count;
} QwMediaAudioDolbyDigitalFrame;

int qwmedia_audio_dolby_digital_probe(const uint8_t *bytes, size_t size);
int qwmedia_audio_dolby_digital_parse(const uint8_t *bytes,
                                 size_t size,
                                 QwMediaAudioDolbyDigitalSource *source,
                                 QwConvertReport *report);
int qwmedia_audio_dolby_digital_next_frame(
    const QwMediaAudioDolbyDigitalSource *source,
    size_t position,
    QwMediaAudioDolbyDigitalFrame *frame);

#endif
