#ifndef QUIREWISE_MEDIA_AUDIO_DTS_BITSTREAM_H
#define QUIREWISE_MEDIA_AUDIO_DTS_BITSTREAM_H

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioDtsBitReader {
    const uint8_t *data;
    size_t size;
    size_t bit_position;
    int little_endian;
    int packed_14bit;
} QwMediaAudioDtsBitReader;

int qwmedia_audio_dts_bit_reader_init(QwMediaAudioDtsBitReader *reader,
                                 const uint8_t *data,
                                 size_t size,
                                 int little_endian,
                                 int packed_14bit);
int qwmedia_audio_dts_bit_reader_read(QwMediaAudioDtsBitReader *reader,
                                 unsigned bit_count,
                                 uint32_t *value);

#endif
