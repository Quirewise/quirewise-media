#ifndef QUIREWISE_MEDIA_AUDIO_CUSTOM_DSF_INPUT_H
#define QUIREWISE_MEDIA_AUDIO_CUSTOM_DSF_INPUT_H

#include "audio_custom_input.h"

int qwmedia_audio_custom_dsf_input_parse(const uint8_t *data,
                                    size_t size,
                                    QwMediaAudioCustomInput *input);
void qwmedia_audio_custom_dsf_input_dispose(QwMediaAudioCustomInput *input);
int qwmedia_audio_custom_dsf_input_next_packet(QwMediaAudioCustomInput *input,
                                          QwMediaAudioCustomPacket *packet);

#endif
