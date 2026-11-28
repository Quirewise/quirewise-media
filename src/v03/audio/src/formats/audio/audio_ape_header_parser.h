#ifndef QUIREWISE_MEDIA_AUDIO_APE_HEADER_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_APE_HEADER_PARSER_H

#include "audio_ape_parser.h"

int qwmedia_audio_ape_header_parse(const uint8_t *bytes,
                              size_t size,
                              QwMediaAudioApeSource *source,
                              QwConvertReport *report);

#endif
