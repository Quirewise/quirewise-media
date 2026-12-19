#include <stdio.h>
#include <string.h>

#include "quirewise/core/core.h"
#include "quirewise/subtitle/subtitle.h"

#include "subtitle_reader.h"

/* --------------------------------------------------------------- formats --- */

static const char *const qw_subtitle_formats[] = {
    "srt", "vtt", "lrc", "ass", "ssa", "sami", "sub", "scc", "ttml"};

static const QwExtension qw_subtitle_extensions[] = {
    {".srt", "srt"},   {".vtt", "vtt"},   {".webvtt", "vtt"},
    {".lrc", "lrc"},   {".ass", "ass"},   {".ssa", "ssa"},
    {".smi", "sami"},  {".sami", "sami"}, {".sub", "sub"},
    {".scc", "scc"},   {".ttml", "ttml"}, {".dfxp", "ttml"}};

static const char *const qw_subtitle_targets[] = {
    "srt", "vtt", "lrc", "ass", "ssa", "sami", "sub", "scc", "ttml"};

static const uint8_t qw_magic_vtt[] = {'W', 'E', 'B', 'V', 'T', 'T'};
static const uint8_t qw_magic_ass[] = {'[', 'S', 'c', 'r', 'i', 'p', 't'};
static const uint8_t qw_magic_sami[] = {'<', 'S', 'A', 'M', 'I'};
static const uint8_t qw_magic_scc[] = {'S', 'c', 'e', 'n', 'a', 'r', 'i', 's',
                                       't', '_', 'S', 'C', 'C'};
static const uint8_t qw_magic_ttml[] = {'<', 't', 't'};

static const QwMagic qw_subtitle_magic[] = {
    {qw_magic_vtt, sizeof(qw_magic_vtt), 0, "vtt", 95},
    {qw_magic_ass, sizeof(qw_magic_ass), 0, "ass", 85},
    {qw_magic_sami, sizeof(qw_magic_sami), 0, "sami", 90},
    {qw_magic_scc, sizeof(qw_magic_scc), 0, "scc", 95},
    {qw_magic_ttml, sizeof(qw_magic_ttml), 0, "ttml", 80}};

/* ---------------------------------------------------------------- helpers --- */

static const char *qw_subtitle_basename(const char *path) {
    const char *slash;
    const char *backslash;
    const char *base;
    if (path == NULL) {
        return "subtitle";
    }
    slash = strrchr(path, '/');
    backslash = strrchr(path, '\\');
    base = path;
    if (slash != NULL && slash + 1 > base) {
        base = slash + 1;
    }
    if (backslash != NULL && backslash + 1 > base) {
        base = backslash + 1;
    }
    return base[0] != '\0' ? base : "subtitle";
}

static int qw_subtitle_status_to_core(int legacy, QwReport *report,
                                      const char *code) {
    QwStatus status;
    switch (legacy) {
    case QWMEDIA_SUBTITLE_READER_INVALID_ARGUMENT:
        status = QW_STATUS_ERR_INVALID_ARGUMENT;
        break;
    case QWMEDIA_SUBTITLE_READER_UNSUPPORTED:
        status = QW_STATUS_ERR_UNSUPPORTED;
        break;
    case QWMEDIA_SUBTITLE_READER_FORMAT_ERROR:
        status = QW_STATUS_ERR_FORMAT;
        break;
    case QWMEDIA_SUBTITLE_READER_DECODE_ERROR:
        status = QW_STATUS_ERR_DECODE;
        break;
    case QWMEDIA_SUBTITLE_READER_OUT_OF_MEMORY:
        status = QW_STATUS_ERR_OUT_OF_MEMORY;
        break;
    case QWMEDIA_SUBTITLE_READER_RESOURCE_LIMIT:
        status = QW_STATUS_ERR_RESOURCE_LIMIT;
        break;
    case QWMEDIA_SUBTITLE_READER_INTERNAL_ERROR:
        status = QW_STATUS_ERR_INTERNAL;
        break;
    default:
        status = QW_STATUS_ERR_INTERNAL;
        break;
    }
    if (report != NULL) {
        qw_report_add_error(report, status, code,
                            "the legacy subtitle codec rejected the input");
    }
    return status;
}

static void qw_subtitle_format_time(uint64_t milliseconds, char *out,
                                    size_t out_size, int comma) {
    uint64_t hours = milliseconds / 3600000u;
    uint64_t minutes = (milliseconds / 60000u) % 60u;
    uint64_t seconds = (milliseconds / 1000u) % 60u;
    uint64_t millis = milliseconds % 1000u;
    (void)snprintf(out, out_size, "%02u:%02u:%02u%c%03u", (unsigned)hours,
                   (unsigned)minutes, (unsigned)seconds, comma ? ',' : '.',
                   (unsigned)millis);
}

static int qw_subtitle_parse_prefix(const char *text, uint64_t *start,
                                    uint64_t *end, const char **body) {
    unsigned h1;
    unsigned m1;
    unsigned s1;
    unsigned ms1;
    unsigned h2;
    unsigned m2;
    unsigned s2;
    unsigned ms2;
    int consumed = 0;

    if (text == NULL || start == NULL || end == NULL || body == NULL) {
        return 0;
    }
    if (sscanf(text, "[%u:%u:%u.%u --> %u:%u:%u.%u]%n", &h1, &m1, &s1, &ms1,
               &h2, &m2, &s2, &ms2, &consumed) != 8) {
        return 0;
    }
    *start = (((uint64_t)h1 * 60u + m1) * 60u + s1) * 1000u + ms1;
    *end = (((uint64_t)h2 * 60u + m2) * 60u + s2) * 1000u + ms2;
    *body = text + consumed;
    while (**body == ' ' || **body == '\t') {
        (*body)++;
    }
    return 1;
}

/* ------------------------------------------------------------------ read --- */

static int qw_subtitle_read(const QwProvider *provider, QwSource *source,
                            const QwReadOptions *options,
                            QwDocumentBuilder *builder, QwReport *report) {
    QwBuffer raw;
    QwLimits limits;
    QwError error;
    QwArena *arena;
    QwSection *section;
    QwMetadata *metadata;
    void *legacy = NULL;
    size_t cue_count;
    size_t index;
    const char *format;
    const char *path;
    int status;

    (void)provider;
    if (options != NULL && options->has_page_range) {
        if (report != NULL) {
            qw_report_add_error(report, QW_STATUS_ERR_UNSUPPORTED,
                                "subtitle/page_range_unsupported",
                                "subtitle files have no pages; a page range does not apply");
        }
        return QW_STATUS_ERR_UNSUPPORTED;
    }
    format = options != NULL && options->format_hint != NULL
                 ? options->format_hint
                 : "srt";
    path = options != NULL ? options->source_path : NULL;

    qw_limits_init(&limits);
    if (options != NULL) {
        limits = options->limits;
    }
    qw_limits_apply_defaults(&limits);
    qw_buffer_init(&raw);
    qw_error_clear(&error);
    status = qw_source_read_all(source, &raw, &limits, &error);
    if (status != QW_STATUS_OK) {
        if (report != NULL) {
            qw_report_set_error(report, &error);
        }
        qw_buffer_free(&raw);
        return status;
    }

    status = qwmedia_subtitle_reader_parse(raw.data, raw.size, format, &legacy);
    if (status != QWMEDIA_SUBTITLE_READER_OK) {
        qw_buffer_free(&raw);
        return qw_subtitle_status_to_core(status, report,
                                          "subtitle/parse_failed");
    }
    cue_count = qwmedia_subtitle_reader_cue_count(legacy);

    status = qw_document_builder_set_source(builder, format, raw.size, path);
    if (status != QW_STATUS_OK) {
        qwmedia_subtitle_reader_free(legacy);
        qw_buffer_free(&raw);
        return status;
    }
    status = qw_document_builder_enable_view(builder, QW_VIEW_FLOW);
    if (status != QW_STATUS_OK) {
        qwmedia_subtitle_reader_free(legacy);
        qw_buffer_free(&raw);
        return status;
    }
    arena = qw_document_builder_arena(builder);
    metadata = qw_document_builder_metadata(builder);
    if (metadata != NULL) {
        metadata->title = qw_arena_strdup(arena, qw_subtitle_basename(path));
    }
    section = qw_builder_add_flow_section(builder);
    if (section == NULL) {
        qwmedia_subtitle_reader_free(legacy);
        qw_buffer_free(&raw);
        return QW_STATUS_ERR_OUT_OF_MEMORY;
    }
    (void)qw_document_builder_add_warning(
        builder, "subtitle/timing_as_text",
        "cue timing is stored in the paragraph text prefix", NULL);

    for (index = 0; index < cue_count; index++) {
        QwMediaSubtitleReaderCue cue;
        QwBlock *block;
        QwRun *run;
        char start_time[20];
        char end_time[20];
        size_t prefix_size;
        size_t text_size;
        char *text;

        memset(&cue, 0, sizeof(cue));
        status = qwmedia_subtitle_reader_cue(legacy, index, &cue);
        if (status != QWMEDIA_SUBTITLE_READER_OK) {
            qwmedia_subtitle_reader_free(legacy);
            qw_buffer_free(&raw);
            return qw_subtitle_status_to_core(status, report,
                                              "subtitle/cue_failed");
        }
        qw_subtitle_format_time(cue.start_milliseconds, start_time,
                                sizeof(start_time), 0);
        qw_subtitle_format_time(cue.end_milliseconds, end_time,
                                sizeof(end_time), 0);
        prefix_size = strlen(start_time) + strlen(end_time) + 8u;
        text_size = prefix_size + cue.text_size + 1u;
        text = (char *)qw_arena_alloc(arena, text_size, 1);
        if (text == NULL) {
            qwmedia_subtitle_reader_free(legacy);
            qw_buffer_free(&raw);
            return QW_STATUS_ERR_OUT_OF_MEMORY;
        }
        (void)snprintf(text, prefix_size + 1u, "[%s --> %s] ", start_time,
                       end_time);
        if (cue.text_size > 0u) {
            memcpy(text + prefix_size, cue.text, cue.text_size);
        }
        text[text_size - 1u] = '\0';

        block = qw_flow_section_add_block(section, QW_BLOCK_PARAGRAPH);
        if (block == NULL) {
            qwmedia_subtitle_reader_free(legacy);
            qw_buffer_free(&raw);
            return QW_STATUS_ERR_OUT_OF_MEMORY;
        }
        block->confidence = 0.95;
        block->has_confidence = 1;
        run = qw_block_add_run(block);
        if (run == NULL) {
            qwmedia_subtitle_reader_free(legacy);
            qw_buffer_free(&raw);
            return QW_STATUS_ERR_OUT_OF_MEMORY;
        }
        run->text = text;
        run->confidence = 0.95;
        run->has_confidence = 1;
    }

    if (report != NULL) {
        QwMetrics *metrics = qw_report_metrics(report);
        metrics->bytes_read = raw.size;
        metrics->blocks = cue_count;
        metrics->runs = cue_count;
    }
    qwmedia_subtitle_reader_free(legacy);
    qw_buffer_free(&raw);
    return QW_STATUS_OK;
}

/* ----------------------------------------------------------------- write --- */

static int qw_subtitle_target_supported(const char *target) {
    size_t i;
    if (target == NULL) {
        return 0;
    }
    for (i = 0;
         i < sizeof(qw_subtitle_targets) / sizeof(qw_subtitle_targets[0]);
         i++) {
        if (strcmp(qw_subtitle_targets[i], target) == 0) {
            return 1;
        }
    }
    return 0;
}

static int qw_subtitle_write_as(const QwDocument *document,
                                const QwWriteOptions *options, QwSink *sink,
                                QwReport *report, const char *target) {
    const QwFlowView *flow;
    QwBuffer srt;
    uint8_t *encoded = NULL;
    size_t encoded_size = 0u;
    size_t section_index;
    size_t block_index;
    size_t run_index;
    unsigned cue_number = 0u;
    int status;

    if (document == NULL || sink == NULL || target == NULL) {
        return QW_STATUS_ERR_INVALID_ARGUMENT;
    }
    if (options != NULL && options->profile != NULL) {
        if (report != NULL) {
            qw_report_add_error(report, QW_STATUS_ERR_UNSUPPORTED,
                                "subtitle/profile_unsupported",
                                "subtitle targets do not support writer profiles");
        }
        return QW_STATUS_ERR_UNSUPPORTED;
    }
    if (!qw_subtitle_target_supported(target)) {
        if (report != NULL) {
            qw_report_add_error(report, QW_STATUS_ERR_UNSUPPORTED,
                                "subtitle/unsupported_target",
                                "the subtitle provider cannot write this target");
        }
        return QW_STATUS_ERR_UNSUPPORTED;
    }
    flow = qw_document_flow(document);
    if (flow == NULL) {
        if (report != NULL) {
            qw_report_add_error(report, QW_STATUS_ERR_UNSUPPORTED,
                                "subtitle/no_flow_view",
                                "the document has no Flow view to project");
        }
        return QW_STATUS_ERR_UNSUPPORTED;
    }

    qw_buffer_init(&srt);
    for (section_index = 0; section_index < flow->section_count;
         section_index++) {
        const QwSection *section = &flow->sections[section_index];
        for (block_index = 0; block_index < section->block_count;
             block_index++) {
            const QwBlock *block = &section->blocks[block_index];
            QwBuffer line;
            uint64_t start = 0u;
            uint64_t end = 0u;
            const char *body = NULL;
            char start_time[20];
            char end_time[20];

            qw_buffer_init(&line);
            for (run_index = 0; run_index < block->run_count; run_index++) {
                const QwRun *run = &block->runs[run_index];
                if (run->text != NULL) {
                    (void)qw_buffer_append_cstr(&line, run->text);
                }
            }
            (void)qw_buffer_terminate(&line);
            if (line.size > 0u &&
                qw_subtitle_parse_prefix((const char *)line.data, &start, &end,
                                         &body)) {
                qw_subtitle_format_time(start, start_time, sizeof(start_time),
                                        1);
                qw_subtitle_format_time(end, end_time, sizeof(end_time), 1);
                cue_number++;
                (void)qw_buffer_appendf(&srt, "%u\n%s --> %s\n", cue_number,
                                        start_time, end_time);
                if (body != NULL && body[0] != '\0') {
                    (void)qw_buffer_append_cstr(&srt, body);
                }
                (void)qw_buffer_append_cstr(&srt, "\n\n");
            }
            qw_buffer_free(&line);
        }
    }

    if (cue_number == 0u) {
        qw_buffer_free(&srt);
        if (report != NULL) {
            qw_report_add_error(report, QW_STATUS_ERR_UNSUPPORTED,
                                "subtitle/no_timed_cues",
                                "the Flow view has no timestamped cue paragraphs");
        }
        return QW_STATUS_ERR_UNSUPPORTED;
    }

    status = qwmedia_subtitle_reader_write_srt(srt.data, srt.size, target, &encoded,
                                         &encoded_size);
    qw_buffer_free(&srt);
    if (status != QWMEDIA_SUBTITLE_READER_OK) {
        return qw_subtitle_status_to_core(status, report,
                                          "subtitle/write_failed");
    }
    status = qw_sink_write_all(sink, encoded, encoded_size);
    qwmedia_subtitle_reader_free_buffer(encoded);
    if (status == QW_STATUS_OK && report != NULL) {
        qw_report_metrics(report)->bytes_written = encoded_size;
    }
    return status;
}

#define QW_SUBTITLE_WRITE_PROVIDER(name, target_id, target_text)               \
    static const char *const qw_subtitle_##name##_formats[] = {target_text};  \
    static const char *const qw_subtitle_##name##_targets[] = {target_text};  \
    static int qw_subtitle_write_##name(const QwProvider *provider,           \
                                        const QwDocument *document,           \
                                        const QwWriteOptions *options,        \
                                        QwSink *sink, QwReport *report) {     \
        (void)provider;                                                       \
        return qw_subtitle_write_as(document, options, sink, report,          \
                                    target_text);                             \
    }                                                                         \
    static const QwProvider qw_subtitle_##name##_provider = {                 \
        "subtitle-" target_id, "1", qw_subtitle_##name##_formats, 1, NULL, 0, \
        {0, QW_TIER_T3, QW_QUALITY_C, 0, NULL},                               \
        {qw_subtitle_##name##_targets, 1, QW_VIEW_MASK(QW_VIEW_FLOW),         \
         QW_VIEW_MASK(QW_VIEW_FLOW), QW_FEATURE_TEXT, QW_TIER_T2,             \
         QW_QUALITY_B, qw_subtitle_write_##name},                             \
        {0, 0, 0, 0, 0, 0, 0},                                                \
        {"corpus/quirewise-media/subtitle@1.0", NULL, 0, "reports/quirewise-media/subtitle.json"}, NULL, 0};

QW_SUBTITLE_WRITE_PROVIDER(srt, "srt", "srt")
QW_SUBTITLE_WRITE_PROVIDER(vtt, "vtt", "vtt")
QW_SUBTITLE_WRITE_PROVIDER(lrc, "lrc", "lrc")
QW_SUBTITLE_WRITE_PROVIDER(ass, "ass", "ass")
QW_SUBTITLE_WRITE_PROVIDER(ssa, "ssa", "ssa")
QW_SUBTITLE_WRITE_PROVIDER(sami, "sami", "sami")
QW_SUBTITLE_WRITE_PROVIDER(sub, "sub", "sub")
QW_SUBTITLE_WRITE_PROVIDER(scc, "scc", "scc")
QW_SUBTITLE_WRITE_PROVIDER(ttml, "ttml", "ttml")

/* -------------------------------------------------------------- provider --- */

static const QwProvider qw_subtitle_provider_descriptor = {
    "subtitle",
    "1",
    qw_subtitle_formats,
    sizeof(qw_subtitle_formats) / sizeof(qw_subtitle_formats[0]),
    qw_subtitle_extensions,
    sizeof(qw_subtitle_extensions) / sizeof(qw_subtitle_extensions[0]),
    {QW_VIEW_MASK(QW_VIEW_FLOW), QW_TIER_T2, QW_QUALITY_B, 0,
     qw_subtitle_read},
    {NULL, 0, QW_VIEW_MASK(QW_VIEW_FLOW), QW_VIEW_MASK(QW_VIEW_FLOW), 0,
     QW_TIER_T3, QW_QUALITY_C, NULL},
    {0, 0, 0, 0, 0, 0, 0},
    {"corpus/quirewise-media/subtitle@1.0", NULL, 0, "reports/quirewise-media/subtitle.json"},
    qw_subtitle_magic,
    sizeof(qw_subtitle_magic) / sizeof(qw_subtitle_magic[0])};

static const QwProvider *const qw_subtitle_write_providers[] = {
    &qw_subtitle_srt_provider,  &qw_subtitle_vtt_provider,
    &qw_subtitle_lrc_provider,  &qw_subtitle_ass_provider,
    &qw_subtitle_ssa_provider,  &qw_subtitle_sami_provider,
    &qw_subtitle_sub_provider,  &qw_subtitle_scc_provider,
    &qw_subtitle_ttml_provider};

const QwProvider *quirewise_subtitle_provider(void) {
    return &qw_subtitle_provider_descriptor;
}

QwStatus quirewise_subtitle_register(QwError *error) {
    size_t i;
    int status = qw_registry_register(&qw_subtitle_provider_descriptor, error);
    if (status != QW_STATUS_OK) {
        return status;
    }
    for (i = 0; i < sizeof(qw_subtitle_write_providers) /
                        sizeof(qw_subtitle_write_providers[0]);
         i++) {
        status = qw_registry_register(qw_subtitle_write_providers[i], error);
        if (status != QW_STATUS_OK) {
            return status;
        }
    }
    return QW_STATUS_OK;
}

