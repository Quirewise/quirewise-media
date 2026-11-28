#ifndef QUIREWISE_MEDIA_AUDIO_WAVE_MPEG_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_WAVE_MPEG_PARSER_H

#include "audio_mpeg_parser.h"
#include "audio_wave_chunks.h"

typedef struct QwMediaAudioWaveMpegSource {
    QwMediaAudioMpegSource mpeg;
    uint64_t sample_count;
    uint16_t codec_delay_samples;
    int has_metadata;
} QwMediaAudioWaveMpegSource;

int qwmedia_audio_wave_mpeg_parse(const uint8_t *bytes,
                             size_t size,
                             QwMediaAudioWaveMpegSource *source,
                             QwConvertReport *report);
int qwmedia_audio_wave_mpeg_parse_chunks(const QwMediaAudioWaveChunks *chunks,
                                    QwMediaAudioWaveMpegSource *source,
                                    QwConvertReport *report);

#endif
