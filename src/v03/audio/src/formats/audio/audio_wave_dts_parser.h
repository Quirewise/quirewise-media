#ifndef QUIREWISE_MEDIA_AUDIO_WAVE_DTS_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_WAVE_DTS_PARSER_H

#include "audio_dts_parser.h"
#include "audio_wave_chunks.h"

typedef struct QwMediaAudioWaveDtsSource {
    QwMediaAudioDtsSource dts;
    uint64_t sample_count;
    int has_metadata;
} QwMediaAudioWaveDtsSource;

int qwmedia_audio_wave_dts_parse(const uint8_t *bytes,
                            size_t size,
                            QwMediaAudioWaveDtsSource *source,
                            QwConvertReport *report);
int qwmedia_audio_wave_dts_parse_chunks(const QwMediaAudioWaveChunks *chunks,
                                   QwMediaAudioWaveDtsSource *source,
                                   QwConvertReport *report);

#endif
