#ifndef QUIREWISE_MEDIA_AUDIO_AIFF_CODEC_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_AIFF_CODEC_PARSER_H

#include "audio_aiff_chunks.h"

typedef enum QwMediaAudioAiffCodec {
    QWMEDIA_AUDIO_AIFF_CODEC_GSM = 1,
    QWMEDIA_AUDIO_AIFF_CODEC_G722,
    QWMEDIA_AUDIO_AIFF_CODEC_G726,
    QWMEDIA_AUDIO_AIFF_CODEC_G728,
    QWMEDIA_AUDIO_AIFF_CODEC_QDMC,
    QWMEDIA_AUDIO_AIFF_CODEC_QDM2,
    QWMEDIA_AUDIO_AIFF_CODEC_QCELP,
    QWMEDIA_AUDIO_AIFF_CODEC_CBD2,
    QWMEDIA_AUDIO_AIFF_CODEC_SDX2,
    QWMEDIA_AUDIO_AIFF_CODEC_ADP4,
    QWMEDIA_AUDIO_AIFF_CODEC_N64,
    QWMEDIA_AUDIO_AIFF_CODEC_ADPCM_XA
} QwMediaAudioAiffCodec;

typedef struct QwMediaAudioAiffCodecSource {
    /* Borrowed from the source buffer; extradata is copied by the decoder
     * adapter when it opens libavcodec.
     */
    const uint8_t *sample_data;
    size_t sample_bytes;
    const uint8_t *extradata;
    size_t extradata_size;
    size_t block_align;
    uint64_t sample_count;
    uint32_t sample_rate;
    uint32_t block_duration;
    uint16_t channels;
    uint16_t sample_bits;
    uint16_t coded_bits;
    QwMediaAudioAiffCodec codec;
    int one_block_per_packet;
    int has_metadata;
} QwMediaAudioAiffCodecSource;

typedef struct QwMediaAudioAiffCodecPacket {
    const uint8_t *data;
    size_t size;
    size_t next_position;
} QwMediaAudioAiffCodecPacket;

int qwmedia_audio_aiff_codec_parse(const uint8_t *bytes,
                              size_t size,
                              QwMediaAudioAiffCodecSource *source,
                              QwConvertReport *report);
int qwmedia_audio_aiff_codec_next_packet(const QwMediaAudioAiffCodecSource *source,
                                    size_t position,
                                    QwMediaAudioAiffCodecPacket *packet);

#endif
