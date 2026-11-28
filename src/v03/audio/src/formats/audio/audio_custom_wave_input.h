#ifndef QUIREWISE_MEDIA_AUDIO_CUSTOM_WAVE_INPUT_H
#define QUIREWISE_MEDIA_AUDIO_CUSTOM_WAVE_INPUT_H

#include "audio_custom_input.h"

int qwmedia_audio_custom_wave_input_parse(const uint8_t *data,
                                     size_t size,
                                     QwMediaAudioCustomInput *input);
int qwmedia_audio_custom_wave64_input_parse(const uint8_t *data,
                                       size_t size,
                                       QwMediaAudioCustomInput *input);

#endif
