#ifndef QUIREWISE_MEDIA_AUDIO_WAVE_IMA_FORMAT_H
#define QUIREWISE_MEDIA_AUDIO_WAVE_IMA_FORMAT_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioWaveImaFormat {
    uint32_t sample_rate;
    uint16_t block_align;
    uint16_t samples_per_block;
    uint16_t channels;
    uint16_t bits_per_sample;
    uint16_t extension_size;
} QwMediaAudioWaveImaFormat;

/* Parses the WAVEFORMATEX payload for Microsoft IMA ADPCM. */
int qwmedia_audio_wave_ima_format_parse(const uint8_t *bytes,
                                  size_t size,
                                  QwMediaAudioWaveImaFormat *format,
                                  QwConvertReport *report);

/* Validates complete IMA ADPCM blocks without interpreting a container. */
int qwmedia_audio_wave_ima_validate_blocks(const uint8_t *data,
                                      size_t size,
                                      uint16_t block_align,
                                      uint16_t channels);

#endif
