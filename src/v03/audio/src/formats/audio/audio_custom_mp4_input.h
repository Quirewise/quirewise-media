#ifndef QUIREWISE_MEDIA_AUDIO_CUSTOM_MP4_INPUT_H
#define QUIREWISE_MEDIA_AUDIO_CUSTOM_MP4_INPUT_H

#include "audio_custom_input.h"

int qwmedia_audio_custom_mp4_input_parse(const uint8_t *data,
                                    size_t size,
                                    size_t requested_audio_track,
                                    QwMediaAudioCustomInput *input);
int qwmedia_audio_custom_mp4_input_next_packet(QwMediaAudioCustomInput *input,
                                          QwMediaAudioCustomPacket *packet);

#endif
