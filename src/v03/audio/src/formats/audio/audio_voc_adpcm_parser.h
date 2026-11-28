#ifndef QUIREWISE_MEDIA_AUDIO_VOC_ADPCM_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_VOC_ADPCM_PARSER_H

#include <stddef.h>
#include <stdint.h>

typedef enum QwMediaAudioVocAdpcmMode {
    QWMEDIA_AUDIO_VOC_ADPCM_MODE_NONE = 0,
    QWMEDIA_AUDIO_VOC_ADPCM_MODE_SBPRO_4,
    QWMEDIA_AUDIO_VOC_ADPCM_MODE_SBPRO_3,
    QWMEDIA_AUDIO_VOC_ADPCM_MODE_SBPRO_2,
    QWMEDIA_AUDIO_VOC_ADPCM_MODE_CT_4
} QwMediaAudioVocAdpcmMode;

int qwmedia_audio_voc_adpcm_mode_from_packing_method(
    uint8_t packing_method,
    QwMediaAudioVocAdpcmMode *mode);
int qwmedia_audio_voc_adpcm_mode_from_codec_tag(uint16_t codec_tag,
                                           uint16_t bits_per_sample,
                                           QwMediaAudioVocAdpcmMode *mode);
uint16_t qwmedia_audio_voc_adpcm_mode_bits_per_sample(QwMediaAudioVocAdpcmMode mode);
int qwmedia_audio_voc_adpcm_mode_supports_channels(QwMediaAudioVocAdpcmMode mode,
                                             uint16_t channels);
int qwmedia_audio_voc_adpcm_sample_count(QwMediaAudioVocAdpcmMode mode,
                                    size_t data_size,
                                    uint16_t channels,
                                    int has_initial_sample,
                                    uint32_t *sample_count);

#endif
