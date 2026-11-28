#ifndef QUIREWISE_MEDIA_AUDIO_MPC_SV8_PARSER_INTERNAL_H
#define QUIREWISE_MEDIA_AUDIO_MPC_SV8_PARSER_INTERNAL_H

#include "audio_mpc_parser.h"

int qwmedia_audio_mpc_sv8_parse(const uint8_t *data,
                           size_t size,
                           QwMediaAudioMpcSource *source);
int qwmedia_audio_mpc_sv8_next_packet(QwMediaAudioMpcSource *source,
                                 QwMediaAudioMpcPacket *packet);

#endif
