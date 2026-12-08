/*
 * The only translation unit that includes the restored v0.3 subtitle headers.
 */

#include <string.h>

#include "quirewise/types/format.h"
#include "quirewise/media/internal/subtitle.h"

#include "subtitle_reader.h"

static int qwlegacy_input_format(const char *format) {
    if (format == NULL) {
        return 0;
    }
    if (strcmp(format, "srt") == 0) {
        return QWMEDIA_SUBTITLE_INPUT_SRT;
    }
    if (strcmp(format, "vtt") == 0 || strcmp(format, "webvtt") == 0) {
        return QWMEDIA_SUBTITLE_INPUT_VTT;
    }
    if (strcmp(format, "lrc") == 0) {
        return QWMEDIA_SUBTITLE_INPUT_LRC;
    }
    if (strcmp(format, "ass") == 0) {
        return QWMEDIA_SUBTITLE_INPUT_ASS;
    }
    if (strcmp(format, "ssa") == 0) {
        return QWMEDIA_SUBTITLE_INPUT_SSA;
    }
    if (strcmp(format, "sami") == 0 || strcmp(format, "smi") == 0) {
        return QWMEDIA_SUBTITLE_INPUT_SAMI;
    }
    if (strcmp(format, "sub") == 0 || strcmp(format, "microdvd") == 0) {
        return QWMEDIA_SUBTITLE_INPUT_MICRODVD;
    }
    if (strcmp(format, "scc") == 0) {
        return QWMEDIA_SUBTITLE_INPUT_SCC;
    }
    if (strcmp(format, "ttml") == 0 || strcmp(format, "dfxp") == 0) {
        return QWMEDIA_SUBTITLE_INPUT_TTML;
    }
    return 0;
}

static int qwlegacy_output_format(const char *target) {
    if (target == NULL) {
        return 0;
    }
    if (strcmp(target, "srt") == 0) {
        return QW_FORMAT_SRT;
    }
    if (strcmp(target, "vtt") == 0) {
        return QW_FORMAT_VTT;
    }
    if (strcmp(target, "lrc") == 0) {
        return QW_FORMAT_LRC;
    }
    if (strcmp(target, "ass") == 0) {
        return QW_FORMAT_ASS;
    }
    if (strcmp(target, "ssa") == 0) {
        return QW_FORMAT_SSA;
    }
    if (strcmp(target, "sami") == 0) {
        return QW_FORMAT_SAMI;
    }
    if (strcmp(target, "sub") == 0 || strcmp(target, "microdvd") == 0) {
        return QW_FORMAT_SUB;
    }
    if (strcmp(target, "scc") == 0) {
        return QW_FORMAT_SCC;
    }
    if (strcmp(target, "ttml") == 0) {
        return QW_FORMAT_TTML;
    }
    return 0;
}

int qwmedia_subtitle_reader_parse(const void *data, size_t size, const char *format,
                            void **out_document) {
    QwMediaSubtitle *document = NULL;
    QwMediaSubtitleStatus status;
    int input_format;

    if (data == NULL || size == 0 || out_document == NULL) {
        return QWMEDIA_SUBTITLE_READER_INVALID_ARGUMENT;
    }
    input_format = qwlegacy_input_format(format);
    if (input_format == 0) {
        return QWMEDIA_SUBTITLE_READER_UNSUPPORTED;
    }
    status = qwmedia_subtitle_parse(data, size,
                               (QwMediaSubtitleInputFormat)input_format, &document);
    if (status != QWMEDIA_SUBTITLE_OK) {
        return (int)status;
    }
    *out_document = document;
    return QWMEDIA_SUBTITLE_READER_OK;
}

void qwmedia_subtitle_reader_free(void *document) {
    qwmedia_subtitle_free((QwMediaSubtitle *)document);
}

size_t qwmedia_subtitle_reader_cue_count(const void *document) {
    QwMediaSubtitleInfo info;
    if (document == NULL) {
        return 0u;
    }
    memset(&info, 0, sizeof(info));
    if (qwmedia_subtitle_get_info((const QwMediaSubtitle *)document, &info) !=
        QWMEDIA_SUBTITLE_OK) {
        return 0u;
    }
    return info.cue_count;
}

int qwmedia_subtitle_reader_cue(const void *document, size_t index,
                          QwMediaSubtitleReaderCue *out_cue) {
    QwMediaSubtitleCueView cue;
    QwMediaSubtitleStatus status;

    if (document == NULL || out_cue == NULL) {
        return QWMEDIA_SUBTITLE_READER_INVALID_ARGUMENT;
    }
    memset(&cue, 0, sizeof(cue));
    status = qwmedia_subtitle_get_cue((const QwMediaSubtitle *)document, index, &cue);
    if (status != QWMEDIA_SUBTITLE_OK) {
        return (int)status;
    }
    out_cue->start_milliseconds = cue.start_milliseconds;
    out_cue->end_milliseconds = cue.end_milliseconds;
    out_cue->end_time_explicit = cue.end_time_explicit;
    out_cue->identifier = cue.identifier;
    out_cue->identifier_size = cue.identifier_size;
    out_cue->settings = cue.settings;
    out_cue->settings_size = cue.settings_size;
    out_cue->text = cue.text;
    out_cue->text_size = cue.text_size;
    return QWMEDIA_SUBTITLE_READER_OK;
}

int qwmedia_subtitle_reader_write_srt(const void *data, size_t size,
                                const char *target, uint8_t **out,
                                size_t *out_size) {
    QwMediaSubtitle *document = NULL;
    QwMediaSubtitleStatus status;
    int output_format;

    if (data == NULL || size == 0 || target == NULL || out == NULL ||
        out_size == NULL) {
        return QWMEDIA_SUBTITLE_READER_INVALID_ARGUMENT;
    }
    output_format = qwlegacy_output_format(target);
    if (output_format == 0) {
        return QWMEDIA_SUBTITLE_READER_UNSUPPORTED;
    }
    status = qwmedia_subtitle_parse(data, size, QWMEDIA_SUBTITLE_INPUT_SRT, &document);
    if (status != QWMEDIA_SUBTITLE_OK) {
        return (int)status;
    }
    *out = NULL;
    *out_size = 0u;
    status = qwmedia_subtitle_write(document, (QwOutputFormat)output_format, NULL,
                               out, out_size, NULL);
    qwmedia_subtitle_free(document);
    return (int)status;
}

void qwmedia_subtitle_reader_free_buffer(void *buffer) {
    qwmedia_subtitle_buffer_free(buffer);
}

