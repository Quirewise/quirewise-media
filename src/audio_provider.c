#include <stdio.h>
#include <string.h>

#include "quirewise/core/core.h"
#include "quirewise/audio/audio.h"

#include "audio_reader.h"

static const char *const qw_audio_formats[] = {
    "wav", "w64", "aiff", "caf", "dsf", "dff", "dss", "m4a", "mkv",
    "webm", "mpc", "wma", "au", "aac", "flac", "mp2", "mp3", "amr",
    "ac3", "dts", "tta", "tak", "wv", "voc", "ape", "ogg"};

static const QwExtension qw_audio_extensions[] = {
    {".wav", "wav"},   {".wave", "wav"}, {".w64", "w64"},
    {".aiff", "aiff"}, {".aif", "aiff"}, {".caf", "caf"},
    {".dsf", "dsf"},   {".dff", "dff"},  {".dss", "dss"},
    {".m4a", "m4a"},   {".mkv", "mkv"},  {".mka", "mkv"},
    {".webm", "webm"}, {".mpc", "mpc"},  {".wma", "wma"},
    {".au", "au"},     {".aac", "aac"},  {".flac", "flac"},
    {".mp2", "mp2"},   {".mp3", "mp3"},  {".amr", "amr"},
    {".ac3", "ac3"},   {".dts", "dts"},  {".tta", "tta"},
    {".tak", "tak"},   {".wv", "wv"},    {".voc", "voc"},
    {".ape", "ape"},   {".ogg", "ogg"},  {".oga", "ogg"},
    {".opus", "ogg"}};

static const uint8_t qw_magic_flac[] = {'f', 'L', 'a', 'C'};
static const uint8_t qw_magic_ogg[] = {'O', 'g', 'g', 'S'};

static const QwMagic qw_audio_magic[] = {
    {qw_magic_flac, sizeof(qw_magic_flac), 0, "flac", 95},
    {qw_magic_ogg, sizeof(qw_magic_ogg), 0, "ogg", 95}};

static const char *qw_audio_basename(const char *path) {
    const char *slash;
    const char *backslash;
    const char *base;
    if (path == NULL) {
        return "audio";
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
    return base[0] != '\0' ? base : "audio";
}

static int qw_audio_status_to_core(int legacy, QwReport *report,
                                   const char *code) {
    QwStatus status;
    switch (legacy) {
    case QWMEDIA_AUDIO_READER_INVALID_ARGUMENT:
        status = QW_STATUS_ERR_INVALID_ARGUMENT;
        break;
    case QWMEDIA_AUDIO_READER_UNSUPPORTED:
        status = QW_STATUS_ERR_UNSUPPORTED;
        break;
    case QWMEDIA_AUDIO_READER_FORMAT_ERROR:
        status = QW_STATUS_ERR_FORMAT;
        break;
    case QWMEDIA_AUDIO_READER_OUT_OF_MEMORY:
        status = QW_STATUS_ERR_OUT_OF_MEMORY;
        break;
    case QWMEDIA_AUDIO_READER_RESOURCE_LIMIT:
        status = QW_STATUS_ERR_RESOURCE_LIMIT;
        break;
    default:
        status = QW_STATUS_ERR_INTERNAL;
        break;
    }
    if (report != NULL) {
        qw_report_add_error(report, status, code,
                            "the legacy audio reader rejected the input");
    }
    return status;
}

static int qw_audio_set_cell(QwArena *arena, QwBlock *table, size_t row,
                             size_t column, const char *text, int header) {
    QwCell *cell = qw_table_cell(table, row, column);
    if (cell == NULL) {
        return QW_STATUS_ERR_OUT_OF_MEMORY;
    }
    cell->row = row;
    cell->column = column;
    cell->row_span = 1u;
    cell->column_span = 1u;
    cell->is_header = header;
    cell->text = qw_arena_strdup(arena, text != NULL ? text : "");
    return cell->text != NULL ? QW_STATUS_OK : QW_STATUS_ERR_OUT_OF_MEMORY;
}

static int qw_audio_number_cell(QwArena *arena, QwBlock *table, size_t row,
                                unsigned long long value) {
    char buffer[32];
    (void)snprintf(buffer, sizeof(buffer), "%llu", value);
    return qw_audio_set_cell(arena, table, row, 1u, buffer, 0);
}

static int qw_audio_read(const QwProvider *provider, QwSource *source,
                         const QwReadOptions *options,
                         QwDocumentBuilder *builder, QwReport *report) {
    QwBuffer raw;
    QwLimits limits;
    QwError error;
    QwMediaAudioReaderInfo info;
    QwArena *arena;
    QwSection *section;
    QwBlock *table;
    QwMetadata *metadata;
    const char *format;
    const char *path;
    int status;

    (void)provider;
    if (options != NULL && options->has_page_range) {
        if (report != NULL) {
            qw_report_add_error(report, QW_STATUS_ERR_UNSUPPORTED,
                                "audio/page_range_unsupported",
                                "audio metadata has no pages; a page range does not apply");
        }
        return QW_STATUS_ERR_UNSUPPORTED;
    }
    format = options != NULL && options->format_hint != NULL
                 ? options->format_hint
                 : "wav";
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
    memset(&info, 0, sizeof(info));
    status = qwmedia_audio_reader_info(raw.data, raw.size, format, &info);
    if (status != QWMEDIA_AUDIO_READER_OK) {
        qw_buffer_free(&raw);
        return qw_audio_status_to_core(status, report, "audio/info_failed");
    }
    status = qw_document_builder_set_source(builder, format, raw.size, path);
    if (status == QW_STATUS_OK) {
        status = qw_document_builder_enable_view(builder, QW_VIEW_FLOW);
    }
    if (status != QW_STATUS_OK) {
        qw_buffer_free(&raw);
        return status;
    }
    arena = qw_document_builder_arena(builder);
    metadata = qw_document_builder_metadata(builder);
    if (metadata != NULL) {
        metadata->title = qw_arena_strdup(arena, qw_audio_basename(path));
    }
    section = qw_builder_add_flow_section(builder);
    table = section != NULL ? qw_flow_section_add_block(section, QW_BLOCK_TABLE)
                            : NULL;
    if (section == NULL || table == NULL ||
        qw_block_init_table(table, 6u, 2u, 1) != QW_STATUS_OK) {
        qw_buffer_free(&raw);
        return QW_STATUS_ERR_OUT_OF_MEMORY;
    }
    status = qw_audio_set_cell(arena, table, 0u, 0u, "field", 1);
    if (status == QW_STATUS_OK) {
        status = qw_audio_set_cell(arena, table, 0u, 1u, "value", 1);
    }
    if (status == QW_STATUS_OK) {
        status = qw_audio_set_cell(arena, table, 1u, 0u, "format", 0);
    }
    if (status == QW_STATUS_OK) {
        status = qw_audio_set_cell(arena, table, 1u, 1u, format, 0);
    }
    if (status == QW_STATUS_OK) {
        status = qw_audio_set_cell(arena, table, 2u, 0u, "codec", 0);
    }
    if (status == QW_STATUS_OK) {
        status = qw_audio_set_cell(arena, table, 2u, 1u,
                                   info.codec_name != NULL ? info.codec_name
                                                           : "unknown",
                                   0);
    }
    if (status == QW_STATUS_OK) {
        status = qw_audio_set_cell(arena, table, 3u, 0u, "sample_rate", 0);
    }
    if (status == QW_STATUS_OK) {
        status = qw_audio_number_cell(arena, table, 3u, info.sample_rate);
    }
    if (status == QW_STATUS_OK) {
        status = qw_audio_set_cell(arena, table, 4u, 0u, "channels", 0);
    }
    if (status == QW_STATUS_OK) {
        status = qw_audio_number_cell(arena, table, 4u, info.channels);
    }
    if (status == QW_STATUS_OK) {
        status = qw_audio_set_cell(arena, table, 5u, 0u, "sample_count", 0);
    }
    if (status == QW_STATUS_OK) {
        status = qw_audio_number_cell(arena, table, 5u, info.sample_count);
    }
    if (status == QW_STATUS_OK) {
        (void)qw_document_builder_add_warning(
            builder, "audio/metadata_only",
            "audio is identified from container metadata; samples are not decoded",
            NULL);
    }
    if (status == QW_STATUS_OK && report != NULL) {
        QwMetrics *metrics = qw_report_metrics(report);
        metrics->bytes_read = raw.size;
        metrics->blocks = 1u;
    }
    qw_buffer_free(&raw);
    return status;
}

static const QwProvider qw_audio_provider_descriptor = {
    "audio",
    "1",
    qw_audio_formats,
    sizeof(qw_audio_formats) / sizeof(qw_audio_formats[0]),
    qw_audio_extensions,
    sizeof(qw_audio_extensions) / sizeof(qw_audio_extensions[0]),
    {QW_VIEW_MASK(QW_VIEW_FLOW), QW_TIER_T3, QW_QUALITY_C, 0, qw_audio_read},
    {NULL, 0, QW_VIEW_MASK(QW_VIEW_FLOW), QW_VIEW_MASK(QW_VIEW_FLOW), 0,
     QW_TIER_T3, QW_QUALITY_C, NULL},
    {0, 0, 0, 0, 0, 0, 0},
    {"corpus/quirewise-media/audio@1.0", NULL, 0, "reports/quirewise-media/audio.json"},
    qw_audio_magic,
    sizeof(qw_audio_magic) / sizeof(qw_audio_magic[0])};

const QwProvider *quirewise_audio_provider(void) {
    return &qw_audio_provider_descriptor;
}

QwStatus quirewise_audio_register(QwError *error) {
    return qw_registry_register(&qw_audio_provider_descriptor, error);
}

