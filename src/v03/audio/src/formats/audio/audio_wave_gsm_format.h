#ifndef QUIREWISE_MEDIA_AUDIO_WAVE_GSM_FORMAT_H
#define QUIREWISE_MEDIA_AUDIO_WAVE_GSM_FORMAT_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioWaveGsmFormat {
    uint32_t sample_rate;
    uint32_t average_bytes_per_second;
    uint16_t block_align;
    uint16_t samples_per_block;
    uint16_t channels;
    uint16_t bits_per_sample;
    uint16_t extension_size;
} QwMediaAudioWaveGsmFormat;

/* Parses only the WAVEFORMATEX and GSM610WAVEFORMAT fields. */
int qwmedia_audio_wave_gsm_format_parse(const uint8_t *bytes,
                                   size_t size,
                                   int little_endian,
                                   QwMediaAudioWaveGsmFormat *format,
                                   QwConvertReport *report);

#endif
