#ifndef QUIREWISE_MEDIA_AUDIO_READER_H
#define QUIREWISE_MEDIA_AUDIO_READER_H

#include <stddef.h>
#include <stdint.h>

#define QWMEDIA_AUDIO_READER_OK 0
#define QWMEDIA_AUDIO_READER_INVALID_ARGUMENT 1
#define QWMEDIA_AUDIO_READER_UNSUPPORTED 2
#define QWMEDIA_AUDIO_READER_FORMAT_ERROR 3
#define QWMEDIA_AUDIO_READER_OUT_OF_MEMORY 4
#define QWMEDIA_AUDIO_READER_RESOURCE_LIMIT 5
#define QWMEDIA_AUDIO_READER_INTERNAL_ERROR 6

typedef struct QwMediaAudioReaderInfo {
    const char *codec_name;
    uint32_t sample_rate;
    uint16_t channels;
    uint64_t sample_count;
} QwMediaAudioReaderInfo;

int qwmedia_audio_reader_info(const void *data, size_t size, const char *format,
                        QwMediaAudioReaderInfo *out_info);

#ifdef __cplusplus
}
#endif

#endif /* QUIREWISE_MEDIA_AUDIO_READER_H */

