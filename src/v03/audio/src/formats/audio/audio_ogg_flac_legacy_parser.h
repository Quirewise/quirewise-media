#ifndef QUIREWISE_MEDIA_AUDIO_OGG_FLAC_LEGACY_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_OGG_FLAC_LEGACY_PARSER_H

#include "audio_flac_parser.h"
#include "audio_ogg_container.h"

int qwmedia_audio_ogg_flac_legacy_parse_headers(
        const uint8_t *bytes,
        size_t size,
        QwMediaAudioFlacSource *flac,
        QwMediaAudioOggPacketBuffer *packet_buffer,
        QwMediaAudioOggPacketCursor *first_audio_cursor);

#endif
