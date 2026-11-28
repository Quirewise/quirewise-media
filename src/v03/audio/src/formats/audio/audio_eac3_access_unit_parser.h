#ifndef QUIREWISE_MEDIA_AUDIO_EAC3_ACCESS_UNIT_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_EAC3_ACCESS_UNIT_PARSER_H

#include "audio_dolby_digital_internal.h"

int qwmedia_audio_eac3_select_substream(
    const uint8_t *bytes,
    size_t size,
    QwMediaAudioDolbyDigitalFrameHeader *selected_header);

int qwmedia_audio_eac3_next_access_unit(
    const QwMediaAudioDolbyDigitalSource *source,
    size_t position,
    QwMediaAudioDolbyDigitalFrame *frame);

#endif
