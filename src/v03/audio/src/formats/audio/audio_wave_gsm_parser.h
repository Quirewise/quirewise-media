#ifndef QUIREWISE_MEDIA_AUDIO_WAVE_GSM_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_WAVE_GSM_PARSER_H

#include "audio_wave_chunks.h"

typedef struct QwMediaAudioWaveGsmSource {
    const uint8_t *data;
    size_t data_size;
    size_t packet_count;
    uint64_t sample_count;
    uint32_t sample_rate;
    uint16_t block_align;
    uint16_t samples_per_block;
    uint16_t channels;
    int has_metadata;
} QwMediaAudioWaveGsmSource;

typedef struct QwMediaAudioWaveGsmFrame {
    const uint8_t *data;
    size_t size;
    size_t next_packet_index;
    uint32_t sample_count;
} QwMediaAudioWaveGsmFrame;

int qwmedia_audio_wave_gsm_parse(const uint8_t *bytes,
                            size_t size,
                            QwMediaAudioWaveGsmSource *source,
                            QwConvertReport *report);
int qwmedia_audio_wave_gsm_parse_chunks(const QwMediaAudioWaveChunks *chunks,
                                   QwMediaAudioWaveGsmSource *source,
                                   QwConvertReport *report);
int qwmedia_audio_wave_gsm_next_frame(const QwMediaAudioWaveGsmSource *source,
                                 size_t packet_index,
                                 QwMediaAudioWaveGsmFrame *frame);

#endif
