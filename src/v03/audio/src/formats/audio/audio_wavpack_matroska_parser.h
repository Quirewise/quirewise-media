#ifndef QUIREWISE_MEDIA_AUDIO_WAVPACK_MATROSKA_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_WAVPACK_MATROSKA_PARSER_H

#include <stddef.h>
#include <stdint.h>

enum {
    QWMEDIA_AUDIO_WAVPACK_MATROSKA_MAX_BLOCKS = 8u
};

typedef struct QwMediaAudioWavpackMatroskaBlock {
    const uint8_t *compressed_data;
    size_t compressed_data_size;
    uint32_t flags;
    uint32_t crc;
} QwMediaAudioWavpackMatroskaBlock;

typedef struct QwMediaAudioWavpackMatroskaPacket {
    uint32_t block_samples;
    size_t block_count;
    int is_hybrid;
    int is_dsd;
    QwMediaAudioWavpackMatroskaBlock blocks[
        QWMEDIA_AUDIO_WAVPACK_MATROSKA_MAX_BLOCKS];
} QwMediaAudioWavpackMatroskaPacket;

/* Rebuilds WavPack blocks stored in Matroska's compact form.
 * With output == NULL, validates the packet and returns the required size. */
int qwmedia_audio_wavpack_matroska_packet_reconstruct(
        const uint8_t *bytes,
        size_t size,
        uint16_t version,
        uint32_t sample_rate,
        uint16_t channels,
        uint8_t *output,
        size_t output_capacity,
        size_t *output_size);
int qwmedia_audio_wavpack_matroska_packet_parse(
        const uint8_t *bytes,
        size_t size,
        uint16_t version,
        uint32_t sample_rate,
        uint16_t channels,
        QwMediaAudioWavpackMatroskaPacket *packet);

#endif
