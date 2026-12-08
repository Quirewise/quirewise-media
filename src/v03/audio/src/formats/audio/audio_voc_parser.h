#ifndef QUIREWISE_MEDIA_AUDIO_VOC_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_VOC_PARSER_H

#include "quirewise/types/format.h"
#include "audio_voc_repeat_parser.h"

#include <stddef.h>
#include <stdint.h>

enum { QWMEDIA_AUDIO_VOC_SILENCE_PACKET_SAMPLES = 4096u };

typedef enum QwMediaAudioVocCodec {
    QWMEDIA_AUDIO_VOC_CODEC_PCM_U8 = 0,
    QWMEDIA_AUDIO_VOC_CODEC_ADPCM_SBPRO_4 = 1,
    QWMEDIA_AUDIO_VOC_CODEC_ADPCM_SBPRO_3 = 2,
    QWMEDIA_AUDIO_VOC_CODEC_ADPCM_SBPRO_2 = 3,
    QWMEDIA_AUDIO_VOC_CODEC_PCM_S16LE = 4,
    QWMEDIA_AUDIO_VOC_CODEC_PCM_ALAW = 6,
    QWMEDIA_AUDIO_VOC_CODEC_PCM_MULAW = 7,
    QWMEDIA_AUDIO_VOC_CODEC_ADPCM_CT = 0x0200
} QwMediaAudioVocCodec;

typedef struct QwMediaAudioVocSource {
    const uint8_t *data;
    size_t size;
    size_t data_start;
    size_t frame_data_end;
    uint64_t sample_count;
    uint32_t sample_rate;
    uint16_t channels;
    uint16_t bits_per_sample;
    QwMediaAudioVocCodec codec;
    int has_metadata;
} QwMediaAudioVocSource;

typedef struct QwMediaAudioVocFrame {
    const uint8_t *data;
    size_t size;
    size_t next_position;
    uint32_t sample_count;
    uint32_t silence_remaining;
    int is_silence;
} QwMediaAudioVocFrame;

int qwmedia_audio_voc_parse(const uint8_t *bytes,
                       size_t size,
                       QwMediaAudioVocSource *source,
                       QwConvertReport *report);
int qwmedia_audio_voc_next_frame(const QwMediaAudioVocSource *source,
                            QwMediaAudioVocCursor *cursor,
                            QwMediaAudioVocFrame *frame);

#endif
