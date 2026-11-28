#ifndef QUIREWISE_MEDIA_AUDIO_CAF_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_CAF_PARSER_H

#include "audio_pcm_parser.h"

int qwmedia_audio_caf_parse_pcm(const uint8_t *bytes,
                           size_t size,
                           QwMediaAudioPcmSource *source,
                           QwConvertReport *report);

#endif
