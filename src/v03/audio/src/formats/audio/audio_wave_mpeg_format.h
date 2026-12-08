#ifndef QUIREWISE_MEDIA_AUDIO_WAVE_MPEG_FORMAT_H
#define QUIREWISE_MEDIA_AUDIO_WAVE_MPEG_FORMAT_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioWaveMpegFormat {
    uint32_t sample_rate;
    uint32_t average_bytes_per_second;
    uint32_t flags;
    uint16_t channels;
    uint16_t block_align;
    uint16_t bits_per_sample;
    uint16_t block_size;
    uint16_t frames_per_block;
    uint16_t codec_delay_samples;
} QwMediaAudioWaveMpegFormat;

/* Parses the WAVEFORMATEX and MPEGLAYER3WAVEFORMAT description only. */
int qwmedia_audio_wave_mpeg_format_parse(const uint8_t *bytes,
                                    size_t size,
                                    int little_endian,
                                    QwMediaAudioWaveMpegFormat *format,
                                    QwConvertReport *report);

#endif
