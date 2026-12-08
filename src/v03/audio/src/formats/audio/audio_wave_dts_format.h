#ifndef QUIREWISE_MEDIA_AUDIO_WAVE_DTS_FORMAT_H
#define QUIREWISE_MEDIA_AUDIO_WAVE_DTS_FORMAT_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioWaveDtsFormat {
    uint32_t sample_rate;
    uint16_t channels;
    uint16_t block_align;
    uint16_t bits_per_sample;
    uint16_t extension_size;
} QwMediaAudioWaveDtsFormat;

/* Parses only the WAVE format tag and WAVEFORMATEX descriptor bounds. */
int qwmedia_audio_wave_dts_format_parse(const uint8_t *bytes,
                                   size_t size,
                                   int little_endian,
                                   QwMediaAudioWaveDtsFormat *format,
                                   QwConvertReport *report);

#endif
