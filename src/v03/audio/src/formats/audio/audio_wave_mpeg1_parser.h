#ifndef QUIREWISE_MEDIA_AUDIO_WAVE_MPEG1_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_WAVE_MPEG1_PARSER_H

#include "audio_mpeg_parser.h"
#include "audio_wave_chunks.h"

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioWaveMpeg1Source {
    QwMediaAudioMpegSource mpeg;
    uint64_t sample_count;
    int has_metadata;
} QwMediaAudioWaveMpeg1Source;

int qwmedia_audio_wave_mpeg1_parse(const uint8_t *bytes,
                              size_t size,
                              QwMediaAudioWaveMpeg1Source *source,
                              QwConvertReport *report);
int qwmedia_audio_wave_mpeg1_parse_chunks(const QwMediaAudioWaveChunks *chunks,
                                    QwMediaAudioWaveMpeg1Source *source,
                                    QwConvertReport *report);

#endif
