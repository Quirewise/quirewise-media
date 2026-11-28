#ifndef QUIREWISE_MEDIA_AUDIO_PCM_SHAPE_H
#define QUIREWISE_MEDIA_AUDIO_PCM_SHAPE_H

#include <stdint.h>

enum {
    QWMEDIA_AUDIO_PCM_MAX_CHANNELS = 64
};

int qwmedia_audio_pcm_rate_channels_supported(uint16_t channels,
                                         uint32_t sample_rate);
int qwmedia_audio_pcm_shape_supported(uint16_t channels,
                                 uint32_t sample_rate,
                                 uint16_t sample_bits,
                                 int floating_point);

#endif
