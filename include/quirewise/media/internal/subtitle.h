#ifndef QUIREWISE_MEDIA_SUBTITLE_H
#define QUIREWISE_MEDIA_SUBTITLE_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum QwMediaSubtitleStatus {
    QWMEDIA_SUBTITLE_OK = 0,
    QWMEDIA_SUBTITLE_INVALID_ARGUMENT = 1,
    QWMEDIA_SUBTITLE_UNSUPPORTED = 2,
    QWMEDIA_SUBTITLE_FORMAT_ERROR = 3,
    QWMEDIA_SUBTITLE_DECODE_ERROR = 4,
    QWMEDIA_SUBTITLE_OUT_OF_MEMORY = 5,
    QWMEDIA_SUBTITLE_RESOURCE_LIMIT = 6,
    QWMEDIA_SUBTITLE_INTERNAL_ERROR = 7
} QwMediaSubtitleStatus;

typedef enum QwMediaSubtitleInputFormat {
    QWMEDIA_SUBTITLE_INPUT_SRT = 1,
    QWMEDIA_SUBTITLE_INPUT_VTT,
    QWMEDIA_SUBTITLE_INPUT_LRC,
    QWMEDIA_SUBTITLE_INPUT_ASS,
    QWMEDIA_SUBTITLE_INPUT_SSA,
    QWMEDIA_SUBTITLE_INPUT_SAMI,
    QWMEDIA_SUBTITLE_INPUT_MICRODVD,
    QWMEDIA_SUBTITLE_INPUT_SCC,
    /* Appended for ABI stability: TTML/DXFP timed text. */
    QWMEDIA_SUBTITLE_INPUT_TTML = 9
} QwMediaSubtitleInputFormat;

typedef struct QwMediaSubtitleInfo {
    QwMediaSubtitleInputFormat input_format;
    size_t cue_count;
    /* MicroDVD frame rate, reduced as a rational; zero for other formats. */
    uint32_t frame_rate_num;
    uint32_t frame_rate_den;
} QwMediaSubtitleInfo;

typedef struct QwMediaSubtitleCueView {
    uint64_t start_milliseconds;
    uint64_t end_milliseconds;
    int end_time_explicit;
    const char *identifier;
    size_t identifier_size;
    const char *settings;
    size_t settings_size;
    const char *text;
    size_t text_size;
} QwMediaSubtitleCueView;

typedef struct QwMediaSubtitle QwMediaSubtitle;

/* The parser copies cue contents; the input buffer may be released on return. */
QwMediaSubtitleStatus qwmedia_subtitle_parse(const void *data,
                                   size_t size,
                                   QwMediaSubtitleInputFormat input_format,
                                   QwMediaSubtitle **out_document);

/*! Fill format, cue count and timing metadata. */
QwMediaSubtitleStatus qwmedia_subtitle_get_info(const QwMediaSubtitle *document,
                                      QwMediaSubtitleInfo *out_info);

/* Cue strings are borrowed until qw_subtitle_free. */
QwMediaSubtitleStatus qwmedia_subtitle_get_cue(const QwMediaSubtitle *document,
                                     size_t index,
                                     QwMediaSubtitleCueView *out_cue);

/*! Release a subtitle document; NULL is accepted. */
void qwmedia_subtitle_free(QwMediaSubtitle *document);

/*
 * Convert the parsed cue list to another supported subtitle format: SRT,
 * WebVTT, LRC, MicroDVD, SAMI, Scenarist SCC, ASS, SSA or TTML. Formats without a
 * writer return QWMEDIA_SUBTITLE_UNSUPPORTED. The result is malloc-owned and must
 * be released with qwmedia_subtitle_buffer_free(); it is not NUL-terminated.
 *
 * Cue features the target format cannot express (per-cue settings, explicit
 * end times, sub-second precision) are dropped and reported in the note.
 */
QwMediaSubtitleStatus qwmedia_subtitle_write(const QwMediaSubtitle *document,
                                   QwOutputFormat output_format,
                                   const QwLegacyConvertOptions *options,
                                   uint8_t **out_data, size_t *out_size,
                                   QwConvertReport *report);

/* Release a buffer returned by qw_subtitle_write(). NULL is accepted. */
void qwmedia_subtitle_buffer_free(void *buffer);

/*! Return a static name for an input format. */
const char *qwmedia_subtitle_format_name(QwMediaSubtitleInputFormat input_format);

#ifdef __cplusplus
}
#endif

#endif
