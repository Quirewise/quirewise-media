#ifndef QUIREWISE_MEDIA_AUDIO_OGG_VORBIS_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_OGG_VORBIS_PARSER_H

#include "audio_ogg_container.h"
#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioOggVorbisSource {
    uint32_t sample_rate;
    uint64_t sample_count;
    uint64_t audio_bytes;
    uint8_t channels;
    uint8_t *decoder_extradata;
    size_t decoder_extradata_size;
    QwMediaAudioOggPacketCursor packet_cursor;
} QwMediaAudioOggVorbisSource;

typedef struct QwMediaAudioOggVorbisFrame {
    const uint8_t *data;
    size_t size;
} QwMediaAudioOggVorbisFrame;

int qwmedia_audio_ogg_vorbis_parse(const uint8_t *bytes,
                              size_t size,
                              QwMediaAudioOggVorbisSource *source,
                              QwConvertReport *report);
int qwmedia_audio_ogg_vorbis_next_frame(QwMediaAudioOggVorbisSource *source,
                                   QwMediaAudioOggPacketBuffer *packet_buffer,
                                   QwMediaAudioOggVorbisFrame *frame);
void qwmedia_audio_ogg_vorbis_source_dispose(QwMediaAudioOggVorbisSource *source);

#endif
