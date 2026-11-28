#ifndef QUIREWISE_MEDIA_AUDIO_OGG_FLAC_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_OGG_FLAC_PARSER_H

#include "audio_flac_parser.h"
#include "audio_ogg_container.h"

typedef struct QwMediaAudioOggFlacSource {
    QwMediaAudioFlacSource flac;
    QwMediaAudioOggPacketCursor packet_cursor;
} QwMediaAudioOggFlacSource;

typedef struct QwMediaAudioOggFlacFrame {
    const uint8_t *data;
    size_t size;
    uint32_t sample_count;
} QwMediaAudioOggFlacFrame;

int qwmedia_audio_ogg_flac_parse(const uint8_t *bytes,
                            size_t size,
                            QwMediaAudioOggFlacSource *source,
                            QwConvertReport *report);
int qwmedia_audio_ogg_flac_next_frame(QwMediaAudioOggFlacSource *source,
                                 QwMediaAudioOggPacketBuffer *packet_buffer,
                                 QwMediaAudioOggFlacFrame *frame);

#endif
