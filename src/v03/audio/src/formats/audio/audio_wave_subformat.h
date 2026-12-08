#ifndef QUIREWISE_MEDIA_AUDIO_WAVE_SUBFORMAT_H
#define QUIREWISE_MEDIA_AUDIO_WAVE_SUBFORMAT_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioWaveSubformat {
    uint16_t format_tag;
    uint16_t sample_bits;
    uint16_t valid_bits;
    uint32_t channel_mask;
    int extensible;
} QwMediaAudioWaveSubformat;

int qwmedia_audio_wave_parse_subformat(const uint8_t *bytes,
                                  size_t size,
                                  int little_endian,
                                  QwMediaAudioWaveSubformat *subformat,
                                  QwConvertReport *report);

#endif
