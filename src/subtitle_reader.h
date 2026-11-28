#ifndef QUIREWISE_MEDIA_SUBTITLE_READER_H
#define QUIREWISE_MEDIA_SUBTITLE_READER_H

#include <stddef.h>
#include <stdint.h>

/* QwMediaSubtitleStatus values used by the internal reader. */
#define QWMEDIA_SUBTITLE_READER_OK 0
#define QWMEDIA_SUBTITLE_READER_INVALID_ARGUMENT 1
#define QWMEDIA_SUBTITLE_READER_UNSUPPORTED 2
#define QWMEDIA_SUBTITLE_READER_FORMAT_ERROR 3
#define QWMEDIA_SUBTITLE_READER_DECODE_ERROR 4
#define QWMEDIA_SUBTITLE_READER_OUT_OF_MEMORY 5
#define QWMEDIA_SUBTITLE_READER_RESOURCE_LIMIT 6
#define QWMEDIA_SUBTITLE_READER_INTERNAL_ERROR 7

typedef struct QwMediaSubtitleReaderCue {
    uint64_t start_milliseconds;
    uint64_t end_milliseconds;
    int end_time_explicit;
    const char *identifier;
    size_t identifier_size;
    const char *settings;
    size_t settings_size;
    const char *text;
    size_t text_size;
} QwMediaSubtitleReaderCue;

/* Parses with the internal cue model. *out_document is opaque and must be
 * released with qwmedia_subtitle_reader_free(). */
int qwmedia_subtitle_reader_parse(const void *data, size_t size, const char *format,
                            void **out_document);
void qwmedia_subtitle_reader_free(void *document);
size_t qwmedia_subtitle_reader_cue_count(const void *document);
int qwmedia_subtitle_reader_cue(const void *document, size_t index,
                          QwMediaSubtitleReaderCue *out_cue);

/* Parses an SRT buffer and writes it as `target`. The result is malloc-owned
 * and released with qwmedia_subtitle_reader_free_buffer(). */
int qwmedia_subtitle_reader_write_srt(const void *data, size_t size,
                                const char *target, uint8_t **out,
                                size_t *out_size);
void qwmedia_subtitle_reader_free_buffer(void *buffer);

#ifdef __cplusplus
}
#endif

#endif /* QUIREWISE_MEDIA_SUBTITLE_READER_H */

