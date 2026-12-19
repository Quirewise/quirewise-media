#include "quirewise/media/internal/subtitle.h"

#include "quirewise/types/status.h"
#include "subtitle_document.h"
#include "quirewise/types/format.h"

#include "../../core/writer_registry.h"

#include <stdlib.h>
#include <string.h>

int qwmedia_subtitle_parse_text_document(const void *input, size_t input_size,
                                    QwInputFormat input_format,
                                    QwMediaSubtitleDocument *out_document,
                                    QwConvertReport *report);
int qwmedia_subtitle_parse_ass_document(const void *input, size_t input_size,
                                   QwInputFormat input_format,
                                   QwMediaSubtitleDocument *out_document,
                                   QwConvertReport *report);
int qwmedia_subtitle_parse_sami_document(const void *input, size_t input_size,
                                    QwMediaSubtitleDocument *out_document,
                                    QwConvertReport *report);
int qwmedia_subtitle_parse_microdvd_document(const void *input, size_t input_size,
                                        QwMediaSubtitleDocument *out_document,
                                        QwConvertReport *report);
int qwmedia_subtitle_parse_scc_document(const void *input, size_t input_size,
                                   QwMediaSubtitleDocument *out_document,
                                   QwConvertReport *report);
int qwmedia_subtitle_parse_ttml_document(const void *input, size_t input_size,
                                    QwMediaSubtitleDocument *out_document,
                                    QwConvertReport *report);

struct QwMediaSubtitle {
    QwMediaSubtitleDocument internal;
};

static int subtitle_input_format_map(QwMediaSubtitleInputFormat input_format,
                                     QwInputFormat *out_format)
{
    if (!out_format) return 0;
    switch (input_format) {
    case QWMEDIA_SUBTITLE_INPUT_SRT: *out_format = QW_FORMAT_SRT; return 1;
    case QWMEDIA_SUBTITLE_INPUT_VTT: *out_format = QW_FORMAT_VTT; return 1;
    case QWMEDIA_SUBTITLE_INPUT_LRC: *out_format = QW_FORMAT_LRC; return 1;
    case QWMEDIA_SUBTITLE_INPUT_ASS: *out_format = QW_FORMAT_ASS; return 1;
    case QWMEDIA_SUBTITLE_INPUT_SSA: *out_format = QW_FORMAT_SSA; return 1;
    case QWMEDIA_SUBTITLE_INPUT_SAMI: *out_format = QW_FORMAT_SAMI; return 1;
    case QWMEDIA_SUBTITLE_INPUT_MICRODVD: *out_format = QW_FORMAT_SUB; return 1;
    case QWMEDIA_SUBTITLE_INPUT_SCC: *out_format = QW_FORMAT_SCC; return 1;
    case QWMEDIA_SUBTITLE_INPUT_TTML: *out_format = QW_FORMAT_TTML; return 1;
    default: return 0;
    }
}

static QwMediaSubtitleStatus subtitle_status_map(int rc)
{
    switch (rc) {
    case QW_STATUS_OK: return QWMEDIA_SUBTITLE_OK;
    case QW_STATUS_ERR_INVALID_ARGUMENT: return QWMEDIA_SUBTITLE_INVALID_ARGUMENT;
    case QW_STATUS_ERR_UNSUPPORTED: return QWMEDIA_SUBTITLE_UNSUPPORTED;
    case QW_STATUS_ERR_FORMAT: return QWMEDIA_SUBTITLE_FORMAT_ERROR;
    case QW_STATUS_ERR_DECODE: return QWMEDIA_SUBTITLE_DECODE_ERROR;
    case QW_STATUS_ERR_OUT_OF_MEMORY: return QWMEDIA_SUBTITLE_OUT_OF_MEMORY;
    case QW_STATUS_ERR_RESOURCE_LIMIT: return QWMEDIA_SUBTITLE_RESOURCE_LIMIT;
    default: return QWMEDIA_SUBTITLE_INTERNAL_ERROR;
    }
}

QwMediaSubtitleStatus qwmedia_subtitle_parse(const void *data,
                                   size_t size,
                                   QwMediaSubtitleInputFormat input_format,
                                   QwMediaSubtitle **out_document)
{
    QwMediaSubtitle *document;
    QwInputFormat internal_format;
    int rc;

    if (out_document) *out_document = NULL;
    if (!data || !size || !out_document ||
        !subtitle_input_format_map(input_format, &internal_format)) {
        return QWMEDIA_SUBTITLE_INVALID_ARGUMENT;
    }
    document = (QwMediaSubtitle *)calloc(1u, sizeof(*document));
    if (!document) return QWMEDIA_SUBTITLE_OUT_OF_MEMORY;

    switch (input_format) {
    case QWMEDIA_SUBTITLE_INPUT_SRT:
    case QWMEDIA_SUBTITLE_INPUT_VTT:
    case QWMEDIA_SUBTITLE_INPUT_LRC:
        rc = qwmedia_subtitle_parse_text_document(data, size, internal_format,
                                             &document->internal, NULL);
        break;
    case QWMEDIA_SUBTITLE_INPUT_ASS:
    case QWMEDIA_SUBTITLE_INPUT_SSA:
        rc = qwmedia_subtitle_parse_ass_document(data, size, internal_format,
                                            &document->internal, NULL);
        break;
    case QWMEDIA_SUBTITLE_INPUT_SAMI:
        rc = qwmedia_subtitle_parse_sami_document(data, size,
                                             &document->internal, NULL);
        break;
    case QWMEDIA_SUBTITLE_INPUT_MICRODVD:
        rc = qwmedia_subtitle_parse_microdvd_document(data, size,
                                                 &document->internal, NULL);
        break;
    case QWMEDIA_SUBTITLE_INPUT_SCC:
        rc = qwmedia_subtitle_parse_scc_document(data, size,
                                            &document->internal, NULL);
        break;
    case QWMEDIA_SUBTITLE_INPUT_TTML:
        rc = qwmedia_subtitle_parse_ttml_document(data, size,
                                             &document->internal, NULL);
        break;
    default:
        free(document);
        return QWMEDIA_SUBTITLE_UNSUPPORTED;
    }
    if (rc != QW_STATUS_OK) {
        qwmedia_subtitle_document_dispose(&document->internal);
        free(document);
        return subtitle_status_map(rc);
    }
    *out_document = document;
    return QWMEDIA_SUBTITLE_OK;
}

QwMediaSubtitleStatus qwmedia_subtitle_get_info(const QwMediaSubtitle *document,
                                      QwMediaSubtitleInfo *out_info)
{
    if (!document || !out_info) return QWMEDIA_SUBTITLE_INVALID_ARGUMENT;
    out_info->input_format = QWMEDIA_SUBTITLE_INPUT_SRT;
    switch (document->internal.input_format) {
    case QW_FORMAT_SRT: out_info->input_format = QWMEDIA_SUBTITLE_INPUT_SRT; break;
    case QW_FORMAT_VTT: out_info->input_format = QWMEDIA_SUBTITLE_INPUT_VTT; break;
    case QW_FORMAT_LRC: out_info->input_format = QWMEDIA_SUBTITLE_INPUT_LRC; break;
    case QW_FORMAT_ASS: out_info->input_format = QWMEDIA_SUBTITLE_INPUT_ASS; break;
    case QW_FORMAT_SSA: out_info->input_format = QWMEDIA_SUBTITLE_INPUT_SSA; break;
    case QW_FORMAT_SAMI: out_info->input_format = QWMEDIA_SUBTITLE_INPUT_SAMI; break;
    case QW_FORMAT_SUB: out_info->input_format = QWMEDIA_SUBTITLE_INPUT_MICRODVD; break;
    case QW_FORMAT_SCC: out_info->input_format = QWMEDIA_SUBTITLE_INPUT_SCC; break;
    case QW_FORMAT_TTML: out_info->input_format = QWMEDIA_SUBTITLE_INPUT_TTML; break;
    default: return QWMEDIA_SUBTITLE_INTERNAL_ERROR;
    }
    out_info->cue_count = document->internal.cue_count;
    out_info->frame_rate_num = document->internal.frame_rate_num;
    out_info->frame_rate_den = document->internal.frame_rate_den;
    return QWMEDIA_SUBTITLE_OK;
}

QwMediaSubtitleStatus qwmedia_subtitle_get_cue(const QwMediaSubtitle *document,
                                     size_t index,
                                     QwMediaSubtitleCueView *out_cue)
{
    const QwMediaSubtitleCue *cue;
    if (!document || !out_cue) return QWMEDIA_SUBTITLE_INVALID_ARGUMENT;
    if (index >= document->internal.cue_count) return QWMEDIA_SUBTITLE_INVALID_ARGUMENT;
    cue = &document->internal.cues[index];
    out_cue->start_milliseconds = cue->start_milliseconds;
    out_cue->end_milliseconds = cue->end_milliseconds;
    out_cue->end_time_explicit = cue->end_time_explicit;
    out_cue->identifier = (const char *)cue->identifier_utf8;
    out_cue->identifier_size = cue->identifier_size;
    out_cue->settings = (const char *)cue->settings_utf8;
    out_cue->settings_size = cue->settings_size;
    out_cue->text = (const char *)cue->text_utf8;
    out_cue->text_size = cue->text_size;
    return QWMEDIA_SUBTITLE_OK;
}

void qwmedia_subtitle_free(QwMediaSubtitle *document)
{
    if (!document) return;
    qwmedia_subtitle_document_dispose(&document->internal);
    free(document);
}

const char *qwmedia_subtitle_format_name(QwMediaSubtitleInputFormat input_format)
{
    static const char *const names[] = {
        "unknown", "srt", "vtt", "lrc", "ass", "ssa", "sami",
        "microdvd", "scc", "ttml"
    };
    if ((unsigned)input_format >= sizeof(names) / sizeof(names[0]))
        return "unknown";
    return names[(unsigned)input_format];
}

QwMediaSubtitleStatus qwmedia_subtitle_write(const QwMediaSubtitle *document,
                                   QwOutputFormat output_format,
                                   const QwLegacyConvertOptions *options,
                                   uint8_t **out_data, size_t *out_size,
                                   QwConvertReport *report)
{
    if (!document || !out_data || !out_size) return QWMEDIA_SUBTITLE_INVALID_ARGUMENT;
    *out_data = NULL;
    *out_size = 0u;
    return subtitle_status_map(qwmedia_write_subtitle_document_to_format(
        &document->internal, output_format, options, out_data, out_size,
        report));
}

void qwmedia_subtitle_buffer_free(void *buffer)
{
    free(buffer);
}
