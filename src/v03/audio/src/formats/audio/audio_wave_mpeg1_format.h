#ifndef QUIREWISE_MEDIA_AUDIO_WAVE_MPEG1_FORMAT_H
#define QUIREWISE_MEDIA_AUDIO_WAVE_MPEG1_FORMAT_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioWaveMpeg1Format {
    uint32_t sample_rate;
    uint32_t bitrate;
    uint16_t block_align;
    uint16_t channels;
    uint8_t layer;
} QwMediaAudioWaveMpeg1Format;

/* Parses WAVEFORMATEX plus the MPEG1WAVEFORMAT extension. */
int qwmedia_audio_wave_mpeg1_format_parse(const uint8_t *bytes,
                                     size_t size,
                                     int little_endian,
                                     QwMediaAudioWaveMpeg1Format *format,
                                     QwConvertReport *report);

#endif
