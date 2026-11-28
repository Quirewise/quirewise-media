#ifndef QUIREWISE_MEDIA_AUDIO_AU_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_AU_PARSER_H

#include "audio_pcm_parser.h"

typedef enum QwMediaAudioAuEncoding {
    QWMEDIA_AUDIO_AU_ENCODING_ULAW = 1u,
    QWMEDIA_AUDIO_AU_ENCODING_LINEAR_8 = 2u,
    QWMEDIA_AUDIO_AU_ENCODING_LINEAR_16 = 3u,
    QWMEDIA_AUDIO_AU_ENCODING_LINEAR_24 = 4u,
    QWMEDIA_AUDIO_AU_ENCODING_LINEAR_32 = 5u,
    QWMEDIA_AUDIO_AU_ENCODING_FLOAT = 6u,
    QWMEDIA_AUDIO_AU_ENCODING_DOUBLE = 7u,
    QWMEDIA_AUDIO_AU_ENCODING_G721_32 = 23u,
    QWMEDIA_AUDIO_AU_ENCODING_G722 = 24u,
    QWMEDIA_AUDIO_AU_ENCODING_G723_24 = 25u,
    QWMEDIA_AUDIO_AU_ENCODING_G723_40 = 26u,
    QWMEDIA_AUDIO_AU_ENCODING_ALAW = 27u,
    QWMEDIA_AUDIO_AU_ENCODING_G726_16 = UINT32_C(0x37323632)
} QwMediaAudioAuEncoding;

typedef struct QwMediaAudioAuSource {
    const uint8_t *samples;
    size_t sample_bytes;
    uint32_t sample_rate;
    uint64_t frames;
    uint32_t encoding;
    uint16_t channels;
    int has_metadata;
} QwMediaAudioAuSource;

int qwmedia_audio_au_parse(const uint8_t *bytes,
                      size_t size,
                      QwMediaAudioAuSource *source,
                      QwConvertReport *report);

int qwmedia_audio_au_parse_pcm(const uint8_t *bytes,
                          size_t size,
                          QwMediaAudioPcmSource *source,
                          QwConvertReport *report);

#endif
