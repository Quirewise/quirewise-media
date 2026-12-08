#ifndef QUIREWISE_MEDIA_AUDIO_OGG_SPEEX_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_OGG_SPEEX_PARSER_H

#include "audio_ogg_container.h"
#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

enum { QWMEDIA_AUDIO_OGG_SPEEX_HEADER_SIZE = 80u };

typedef struct QwMediaAudioOggSpeexSource {
    uint32_t sample_rate;
    uint32_t samples_per_packet;
    uint64_t sample_count;
    uint64_t audio_bytes;
    uint8_t channels;
    uint8_t speex_header[QWMEDIA_AUDIO_OGG_SPEEX_HEADER_SIZE];
    QwMediaAudioOggPacketCursor packet_cursor;
} QwMediaAudioOggSpeexSource;

typedef struct QwMediaAudioOggSpeexFrame {
    const uint8_t *data;
    size_t size;
    uint32_t sample_count;
} QwMediaAudioOggSpeexFrame;

int qwmedia_audio_ogg_speex_parse(const uint8_t *bytes,
                             size_t size,
                             QwMediaAudioOggSpeexSource *source,
                             QwConvertReport *report);
int qwmedia_audio_ogg_speex_next_frame(QwMediaAudioOggSpeexSource *source,
                                  QwMediaAudioOggPacketBuffer *packet_buffer,
                                  QwMediaAudioOggSpeexFrame *frame);

#endif
