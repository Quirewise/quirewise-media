/*
 * Subtitle timeline normalization: chronological order with stable equal-start
 * ordering, overlap-preserving SRT/WebVTT round trips, and half-up rounding at
 * the millisecond, centisecond and frame boundaries.
 */

#include <quirewise/media/internal/subtitle.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failures = 0;
static int checks = 0;

#define CHECK(condition, ...) do {                                           \
    ++checks;                                                                \
    if (!(condition)) {                                                      \
        ++failures;                                                          \
        fprintf(stderr, "FAIL line %d: ", __LINE__);                         \
        fprintf(stderr, __VA_ARGS__);                                        \
        fputc('\n', stderr);                                                 \
    }                                                                        \
} while (0)

typedef struct ExpectedCue {
    uint64_t start;
    uint64_t end;
    const char *id;
    const char *settings;
    const char *text;
} ExpectedCue;

static int slice_equals(const char *actual, size_t actual_size,
                        const char *expected)
{
    size_t expected_size = expected ? strlen(expected) : 0u;
    if (actual_size != expected_size) return 0;
    return expected_size == 0u || memcmp(actual, expected, expected_size) == 0;
}

static int contains(const uint8_t *data, size_t size, const char *needle)
{
    size_t needle_size = strlen(needle);
    size_t index;
    if (!needle_size || needle_size > size) return 0;
    for (index = 0u; index + needle_size <= size; ++index) {
        if (memcmp(data + index, needle, needle_size) == 0) return 1;
    }
    return 0;
}

static QwMediaSubtitle *parse_subtitle(const char *text,
                                       QwMediaSubtitleInputFormat format,
                                       const char *label)
{
    QwMediaSubtitle *document = NULL;
    QwMediaSubtitleStatus status = qwmedia_subtitle_parse(
        text, strlen(text), format, &document);
    CHECK(status == QWMEDIA_SUBTITLE_OK && document != NULL,
          "%s parse status=%d", label, (int)status);
    if (status != QWMEDIA_SUBTITLE_OK) return NULL;
    return document;
}

static uint8_t *write_subtitle(const QwMediaSubtitle *document,
                               QwOutputFormat format, QwConvertReport *report,
                               size_t *out_size, const char *label)
{
    uint8_t *output = NULL;
    size_t size = 0u;
    QwMediaSubtitleStatus status;
    memset(report, 0, sizeof(*report));
    status = qwmedia_subtitle_write(document, format, NULL, &output, &size,
                                   report);
    CHECK(status == QWMEDIA_SUBTITLE_OK && output != NULL && size != 0u,
          "%s write status=%d note=%s", label, (int)status, report->note);
    if (status != QWMEDIA_SUBTITLE_OK) return NULL;
    *out_size = size;
    return output;
}

static void check_document(const char *bytes, size_t size,
                           QwMediaSubtitleInputFormat format,
                           const ExpectedCue *expected, size_t count,
                           const char *label)
{
    QwMediaSubtitle *document = NULL;
    QwMediaSubtitleInfo info;
    size_t index;
    QwMediaSubtitleStatus status = qwmedia_subtitle_parse(bytes, size, format,
                                                          &document);
    CHECK(status == QWMEDIA_SUBTITLE_OK && document != NULL,
          "%s reparse status=%d", label, (int)status);
    if (status != QWMEDIA_SUBTITLE_OK) return;
    memset(&info, 0, sizeof(info));
    CHECK(qwmedia_subtitle_get_info(document, &info) == QWMEDIA_SUBTITLE_OK &&
              info.cue_count == count,
          "%s cue count=%zu expected=%zu", label,
          (size_t)info.cue_count, count);
    for (index = 0u; index < count; ++index) {
        QwMediaSubtitleCueView cue;
        memset(&cue, 0, sizeof(cue));
        if (qwmedia_subtitle_get_cue(document, index, &cue) !=
            QWMEDIA_SUBTITLE_OK) {
            CHECK(0, "%s cue %zu unavailable", label, index);
            continue;
        }
        CHECK(cue.start_milliseconds == expected[index].start &&
                  cue.end_milliseconds == expected[index].end,
              "%s cue %zu timing=%llu..%llu expected=%llu..%llu", label,
              index, (unsigned long long)cue.start_milliseconds,
              (unsigned long long)cue.end_milliseconds,
              (unsigned long long)expected[index].start,
              (unsigned long long)expected[index].end);
        if (expected[index].id != NULL)
            CHECK(slice_equals(cue.identifier, cue.identifier_size,
                               expected[index].id),
                  "%s cue %zu identifier mismatch", label, index);
        if (expected[index].settings != NULL)
            CHECK(slice_equals(cue.settings, cue.settings_size,
                               expected[index].settings),
                  "%s cue %zu settings mismatch", label, index);
        CHECK(slice_equals(cue.text, cue.text_size, expected[index].text),
              "%s cue %zu text mismatch", label, index);
    }
    qwmedia_subtitle_free(document);
}

static void test_srt_vtt_order_and_overlap(void)
{
    static const char srt[] =
        "10\r\n"
        "00:00:05,000 --> 00:00:08,000\r\n"
        "late\r\n\r\n"
        "11\r\n"
        "00:00:01,000 --> 00:00:04,000\r\n"
        "same first\r\n\r\n"
        "12\r\n"
        "00:00:01,000 --> 00:00:02,500\r\n"
        "same second\r\n\r\n"
        "13\r\n"
        "00:00:02,000 --> 00:00:06,000\r\n"
        "overlap mid\r\n";
    static const ExpectedCue expected[] = {
        {1000u, 4000u, "11", NULL, "same first"},
        {1000u, 2500u, "12", NULL, "same second"},
        {2000u, 6000u, "13", NULL, "overlap mid"},
        {5000u, 8000u, "10", NULL, "late"}
    };
    static const char vtt[] =
        "WEBVTT\n\n"
        "vtt-late\n"
        "00:05.000 --> 00:08.000\n"
        "late\n\n"
        "vtt-first\n"
        "00:01.000 --> 00:04.000 align:start line:0\n"
        "same first\n\n"
        "vtt-second\n"
        "00:01.000 --> 00:02.500 align:end\n"
        "same second\n";
    static const ExpectedCue expected_vtt[] = {
        {1000u, 4000u, "vtt-first", "align:start line:0", "same first"},
        {1000u, 2500u, "vtt-second", "align:end", "same second"},
        {5000u, 8000u, "vtt-late", NULL, "late"}
    };
    QwMediaSubtitle *document;
    QwConvertReport report;
    uint8_t *output;
    size_t output_size = 0u;

    document = parse_subtitle(srt, QWMEDIA_SUBTITLE_INPUT_SRT, "SRT overlap");
    if (document != NULL) {
        size_t index;
        for (index = 0u; index < sizeof(expected) / sizeof(expected[0]); ++index) {
            QwMediaSubtitleCueView cue;
            memset(&cue, 0, sizeof(cue));
            CHECK(qwmedia_subtitle_get_cue(document, index, &cue) ==
                      QWMEDIA_SUBTITLE_OK &&
                      cue.start_milliseconds == expected[index].start &&
                      cue.end_milliseconds == expected[index].end &&
                      slice_equals(cue.identifier, cue.identifier_size,
                                   expected[index].id) &&
                      slice_equals(cue.text, cue.text_size, expected[index].text),
                  "SRT parsed cue %zu order/timing mismatch", index);
        }
        output = write_subtitle(document, QW_FORMAT_SRT, &report, &output_size,
                                "SRT output");
        if (output != NULL) {
            check_document((const char *)output, output_size,
                           QWMEDIA_SUBTITLE_INPUT_SRT, expected,
                           sizeof(expected) / sizeof(expected[0]),
                           "SRT round trip");
            qwmedia_subtitle_buffer_free(output);
            output = NULL;
        }
        output = write_subtitle(document, QW_FORMAT_VTT, &report, &output_size,
                                "VTT from SRT");
        if (output != NULL) {
            check_document((const char *)output, output_size,
                           QWMEDIA_SUBTITLE_INPUT_VTT, expected,
                           sizeof(expected) / sizeof(expected[0]),
                           "VTT from SRT round trip");
            qwmedia_subtitle_buffer_free(output);
        }
        qwmedia_subtitle_free(document);
    }

    document = parse_subtitle(vtt, QWMEDIA_SUBTITLE_INPUT_VTT, "VTT overlap");
    if (document != NULL) {
        output = write_subtitle(document, QW_FORMAT_VTT, &report, &output_size,
                                "VTT output");
        if (output != NULL) {
            check_document((const char *)output, output_size,
                           QWMEDIA_SUBTITLE_INPUT_VTT, expected_vtt,
                           sizeof(expected_vtt) / sizeof(expected_vtt[0]),
                           "VTT round trip");
            qwmedia_subtitle_buffer_free(output);
            output = NULL;
        }
        output = write_subtitle(document, QW_FORMAT_SRT, &report, &output_size,
                                "SRT from VTT");
        if (output != NULL) {
            static const ExpectedCue srt_expected[] = {
                {1000u, 4000u, "vtt-first", NULL, "same first"},
                {1000u, 2500u, "vtt-second", NULL, "same second"},
                {5000u, 8000u, "vtt-late", NULL, "late"}
            };
            CHECK(contains((const uint8_t *)report.note,
                           strlen(report.note), "drops WebVTT cue settings"),
                  "VTT-to-SRT note reports dropped settings: %s", report.note);
            check_document((const char *)output, output_size,
                           QWMEDIA_SUBTITLE_INPUT_SRT, srt_expected,
                           sizeof(srt_expected) / sizeof(srt_expected[0]),
                           "SRT from VTT drop");
            qwmedia_subtitle_buffer_free(output);
        }
        qwmedia_subtitle_free(document);
    }
}

static void test_ass_order_and_rounding(void)
{
    static const char ass_input[] =
        "[Script Info]\n"
        "ScriptType: v4.00+\n"
        "\n"
        "[Events]\n"
        "Format: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, "
        "Effect, Text\n"
        "Dialogue: 0,0:00:05.00,0:00:06.00,Default,,0,0,0,,late\n"
        "Dialogue: 0,0:00:01.00,0:00:03.00,Default,,0,0,0,,same-first\n"
        "Dialogue: 0,0:00:01.00,0:00:02.00,Default,,0,0,0,,same-second\n";
    static const ExpectedCue ass_order[] = {
        {1000u, 3000u, NULL, NULL, "same-first"},
        {1000u, 2000u, NULL, NULL, "same-second"},
        {5000u, 6000u, NULL, NULL, "late"}
    };
    static const char srt_rounding[] =
        "1\n"
        "00:00:00,001 --> 00:00:00,004\n"
        "short cue\n\n"
        "2\n"
        "00:00:01,005 --> 00:00:01,994\n"
        "centisecond half up\n\n"
        "3\n"
        "00:00:01,995 --> 00:00:02,500\n"
        "carry into next second\n";
    static const ExpectedCue srt_expected[] = {
        {1u, 4u, NULL, NULL, "short cue"},
        {1005u, 1994u, NULL, NULL, "centisecond half up"},
        {1995u, 2500u, NULL, NULL, "carry into next second"}
    };
    static const ExpectedCue ass_after_rounding[] = {
        {0u, 10u, NULL, NULL, "short cue"},
        {1010u, 1990u, NULL, NULL, "centisecond half up"},
        {2000u, 2500u, NULL, NULL, "carry into next second"}
    };
    QwMediaSubtitle *document;
    QwConvertReport report;
    uint8_t *output;
    size_t output_size = 0u;

    document = parse_subtitle(ass_input, QWMEDIA_SUBTITLE_INPUT_ASS, "ASS input");
    if (document != NULL) {
        output = write_subtitle(document, QW_FORMAT_ASS, &report, &output_size,
                                "ASS output");
        if (output != NULL) {
            check_document((const char *)output, output_size,
                           QWMEDIA_SUBTITLE_INPUT_ASS, ass_order,
                           sizeof(ass_order) / sizeof(ass_order[0]),
                           "ASS stable round trip");
            qwmedia_subtitle_buffer_free(output);
            output = NULL;
        }
        qwmedia_subtitle_free(document);
    }

    check_document(srt_rounding, sizeof(srt_rounding) - 1u,
                   QWMEDIA_SUBTITLE_INPUT_SRT, srt_expected,
                   sizeof(srt_expected) / sizeof(srt_expected[0]),
                   "SRT millisecond timings before ASS rounding");
    document = parse_subtitle(srt_rounding, QWMEDIA_SUBTITLE_INPUT_SRT,
                              "SRT rounding source");
    if (document != NULL) {
        output = write_subtitle(document, QW_FORMAT_ASS, &report, &output_size,
                                "ASS rounding");
        if (output != NULL) {
            CHECK(contains(output, output_size, "0:00:00.00,0:00:00.01"),
                  "ASS extends a sub-centisecond cue instead of writing zero length");
            CHECK(contains(output, output_size, "0:00:01.01,0:00:01.99"),
                  "ASS rounds 1005 ms up and 1994 ms down");
            CHECK(contains(output, output_size, "0:00:02.00,0:00:02.50"),
                  "ASS carries 1995 ms to the next centisecond second");
            CHECK(contains((const uint8_t *)report.note, strlen(report.note),
                           "extended"),
                  "ASS note reports the short-cue extension: %s", report.note);
            check_document((const char *)output, output_size,
                           QWMEDIA_SUBTITLE_INPUT_ASS, ass_after_rounding,
                           sizeof(ass_after_rounding) /
                               sizeof(ass_after_rounding[0]),
                           "ASS rounded reparse");
            qwmedia_subtitle_buffer_free(output);
            output = NULL;
        }
        qwmedia_subtitle_free(document);
    }
}

static void test_lrc_rounding(void)
{
    static const char srt[] =
        "1\n"
        "00:00:00,994 --> 00:00:01,500\n"
        "down\n\n"
        "2\n"
        "00:00:00,995 --> 00:00:02,000\n"
        "half up\n\n"
        "3\n"
        "00:00:09,995 --> 00:00:11,000\n"
        "carry\n";
    static const ExpectedCue expected[] = {
        {990u, 5990u, NULL, NULL, "down"},
        {1000u, 6000u, NULL, NULL, "half up"},
        {10000u, 15000u, NULL, NULL, "carry"}
    };
    QwMediaSubtitle *document;
    QwConvertReport report;
    uint8_t *output;
    size_t output_size = 0u;

    document = parse_subtitle(srt, QWMEDIA_SUBTITLE_INPUT_SRT, "LRC source");
    if (document == NULL) return;
    output = write_subtitle(document, QW_FORMAT_LRC, &report, &output_size,
                            "LRC rounding");
    if (output != NULL) {
        CHECK(contains(output, output_size, "[00:00.99]"),
              "LRC rounds 994 ms down to 990 ms");
        CHECK(contains(output, output_size, "[00:01.00]"),
              "LRC rounds 995 ms half up to the next second");
        CHECK(contains(output, output_size, "[00:10.00]"),
              "LRC carries 9.995 s to 10.00 s");
        CHECK(contains((const uint8_t *)report.note, strlen(report.note),
                       "rounded to centiseconds"),
              "LRC note reports rounding, not truncation: %s", report.note);
        check_document((const char *)output, output_size,
                       QWMEDIA_SUBTITLE_INPUT_LRC, expected,
                       sizeof(expected) / sizeof(expected[0]),
                       "LRC rounded reparse");
        qwmedia_subtitle_buffer_free(output);
    }
    qwmedia_subtitle_free(document);
}

static void test_ttml_timebases(void)
{
    static const char ttml[] =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
        "<!-- declaration and comment precede the root element -->\n"
        "<tt xmlns=\"http://www.w3.org/ns/ttml\" "
        "xmlns:ttp=\"http://www.w3.org/ns/ttml#parameter\" ttp:frameRate=\"16\">"
        "<body><div>"
        "<p begin=\"00:00:02:00\" end=\"00:00:03:00\">late</p>"
        "<p begin=\"00:00:00:01\" end=\"00:00:02:00\">frame half</p>"
        "<p begin=\"00:00:00.9995\" end=\"00:00:02.0005\">fraction carry</p>"
        "<p begin=\"1h\" end=\"1.00001h\">hours</p>"
        "<p begin=\"500ms\" end=\"1s\">offset</p>"
        "<p begin=\"1.5ms\" end=\"0.5s\">half millisecond</p>"
        "</div></body></tt>";
    static const ExpectedCue expected[] = {
        {2u, 500u, NULL, NULL, "half millisecond"},
        {63u, 2000u, NULL, NULL, "frame half"},
        {500u, 1000u, NULL, NULL, "offset"},
        {1000u, 2001u, NULL, NULL, "fraction carry"},
        {2000u, 3000u, NULL, NULL, "late"},
        {3600000u, 3600036u, NULL, NULL, "hours"}
    };
    QwMediaSubtitle *document;
    QwConvertReport report;
    uint8_t *output;
    size_t output_size = 0u;

    document = parse_subtitle(ttml, QWMEDIA_SUBTITLE_INPUT_TTML, "TTML timebase");
    if (document == NULL) return;
    {
        size_t index;
        for (index = 0u; index < sizeof(expected) / sizeof(expected[0]); ++index) {
            QwMediaSubtitleCueView cue;
            memset(&cue, 0, sizeof(cue));
            CHECK(qwmedia_subtitle_get_cue(document, index, &cue) ==
                      QWMEDIA_SUBTITLE_OK &&
                      cue.start_milliseconds == expected[index].start &&
                      cue.end_milliseconds == expected[index].end &&
                      slice_equals(cue.text, cue.text_size, expected[index].text),
                  "TTML cue %zu got %llu..%llu expected %llu..%llu", index,
                  (unsigned long long)cue.start_milliseconds,
                  (unsigned long long)cue.end_milliseconds,
                  (unsigned long long)expected[index].start,
                  (unsigned long long)expected[index].end);
        }
    }
    output = write_subtitle(document, QW_FORMAT_TTML, &report, &output_size,
                            "TTML millisecond output");
    if (output != NULL) {
        CHECK(contains(output, output_size, "begin=\"00:00:00.063\""),
              "TTML writer emits the rounded frame time in milliseconds");
        check_document((const char *)output, output_size,
                       QWMEDIA_SUBTITLE_INPUT_TTML, expected,
                       sizeof(expected) / sizeof(expected[0]),
                       "TTML millisecond round trip");
        qwmedia_subtitle_buffer_free(output);
    }
    qwmedia_subtitle_free(document);
}

static void test_ttml_large_times(void)
{
    static const char within[] =
        "1\n"
        "02000:00:00,000 --> 02000:00:01,500\n"
        "large but representable\n";
    static const ExpectedCue expected[] = {
        {7200000000u, 7200001500u, NULL, NULL, "large but representable"}
    };
    static const char beyond[] =
        "1\n"
        "100001:00:00,000 --> 100001:00:01,500\n"
        "outside the TTML clock window\n";
    QwMediaSubtitle *document;
    QwConvertReport report;
    uint8_t *output;
    size_t output_size = 0u;

    document = parse_subtitle(within, QWMEDIA_SUBTITLE_INPUT_SRT,
                              "large TTML time source");
    if (document != NULL) {
        output = write_subtitle(document, QW_FORMAT_TTML, &report, &output_size,
                                "large TTML time");
        if (output != NULL) {
            CHECK(contains(output, output_size, "begin=\"2000:00:00.000\""),
                  "TTML writer preserves hours beyond the 32-bit millisecond range");
            CHECK(contains(output, output_size, "end=\"2000:00:01.500\""),
                  "TTML writer preserves the large end time");
            check_document((const char *)output, output_size,
                           QWMEDIA_SUBTITLE_INPUT_TTML, expected,
                           sizeof(expected) / sizeof(expected[0]),
                           "large TTML round trip");
            qwmedia_subtitle_buffer_free(output);
        }
        qwmedia_subtitle_free(document);
    }

    document = parse_subtitle(beyond, QWMEDIA_SUBTITLE_INPUT_SRT,
                              "out-of-window TTML time source");
    if (document != NULL) {
        uint8_t *rejected = (uint8_t *)(uintptr_t)1u;
        size_t rejected_size = 77u;
        memset(&report, 0, sizeof(report));
        CHECK(qwmedia_subtitle_write(document, QW_FORMAT_TTML, NULL,
                                     &rejected, &rejected_size, &report) ==
                      QWMEDIA_SUBTITLE_RESOURCE_LIMIT &&
                  rejected == NULL && rejected_size == 0u &&
                  strstr(report.note, "100000:59:59.999") != NULL,
              "TTML writer rejects times outside its clock window: %s",
              report.note);
        qwmedia_subtitle_free(document);
    }
}

static void test_frame_timebases(void)
{
    static const char microdvd_srt[] =
        "1\n"
        "00:00:01,000 --> 00:00:01,200\n"
        "frames\n";
    static const char scc_srt[] =
        "1\n"
        "00:00:01,017 --> 00:00:01,200\n"
        "closed captions\n";
    static const ExpectedCue microdvd_expected[] = {
        {1001u, 1210u, NULL, NULL, "frames"}
    };
    static const ExpectedCue scc_expected[] = {
        {1033u, 1198u, NULL, NULL, "closed captions"}
    };
    QwMediaSubtitle *document;
    QwConvertReport report;
    uint8_t *output;
    size_t output_size = 0u;

    document = parse_subtitle(microdvd_srt, QWMEDIA_SUBTITLE_INPUT_SRT,
                              "MicroDVD source");
    if (document != NULL) {
        output = write_subtitle(document, QW_FORMAT_SUB, &report, &output_size,
                                "MicroDVD frame rounding");
        if (output != NULL) {
            CHECK(contains(output, output_size, "{1}{}23.976\n"),
                  "MicroDVD output declares the assumed frame rate");
            CHECK(contains(output, output_size, "{24}{29}frames"),
                  "MicroDVD rounds 1000 ms and 1200 ms to frames 24..29");
            CHECK(contains((const uint8_t *)report.note, strlen(report.note),
                           "assumed 23.976 fps"),
                  "MicroDVD reports its frame timebase: %s", report.note);
            check_document((const char *)output, output_size,
                           QWMEDIA_SUBTITLE_INPUT_MICRODVD, microdvd_expected,
                           sizeof(microdvd_expected) /
                               sizeof(microdvd_expected[0]),
                           "MicroDVD frame reparse");
            qwmedia_subtitle_buffer_free(output);
        }
        qwmedia_subtitle_free(document);
    }

    document = parse_subtitle(scc_srt, QWMEDIA_SUBTITLE_INPUT_SRT, "SCC source");
    if (document != NULL) {
        output = write_subtitle(document, QW_FORMAT_SCC, &report, &output_size,
                                "SCC frame rounding");
        if (output != NULL) {
            CHECK(contains(output, output_size, "00:00:01:01\t") &&
                      contains(output, output_size, "\n00:00:01:06\t"),
                  "SCC rounds 1017 ms to frame 1 (1033 ms) and 1200 ms to frame 6 (1198 ms)");
            check_document((const char *)output, output_size,
                           QWMEDIA_SUBTITLE_INPUT_SCC, scc_expected,
                           sizeof(scc_expected) / sizeof(scc_expected[0]),
                           "SCC frame reparse");
            qwmedia_subtitle_buffer_free(output);
        }
        qwmedia_subtitle_free(document);
    }
}

static void test_missing_subtitle_rejected(void)
{
    static const uint8_t wav[] = {
        'R','I','F','F', 36u,0u,0u,0u, 'W','A','V','E', 'f','m','t',' ',
        16u,0u,0u,0u, 1u,0u, 1u,0u, 0x80u,0x3eu,0u,0u, 0x40u,0x1fu,0u,0u,
        2u,0u, 16u,0u, 'd','a','t','a', 0u,0u,0u,0u
    };
    QwMediaSubtitle *document = (QwMediaSubtitle *)(uintptr_t)1u;
    QwMediaSubtitleStatus audio_as_srt, audio_as_vtt, audio_as_ttml;

    audio_as_srt = qwmedia_subtitle_parse(wav, sizeof(wav),
                                          QWMEDIA_SUBTITLE_INPUT_SRT,
                                          &document);
    CHECK(audio_as_srt == QWMEDIA_SUBTITLE_DECODE_ERROR && document == NULL,
          "WAV without subtitle track is not SRT: status=%d doc=%p",
          (int)audio_as_srt, (void *)document);
    document = (QwMediaSubtitle *)(uintptr_t)1u;
    audio_as_vtt = qwmedia_subtitle_parse(wav, sizeof(wav),
                                          QWMEDIA_SUBTITLE_INPUT_VTT,
                                          &document);
    CHECK(audio_as_vtt == QWMEDIA_SUBTITLE_DECODE_ERROR && document == NULL,
          "WAV without subtitle track is not WebVTT: status=%d doc=%p",
          (int)audio_as_vtt, (void *)document);
    audio_as_ttml = qwmedia_subtitle_parse(wav, sizeof(wav),
                                           QWMEDIA_SUBTITLE_INPUT_TTML,
                                           &document);
    CHECK(audio_as_ttml == QWMEDIA_SUBTITLE_UNSUPPORTED && document == NULL,
          "WAV without subtitle track is not TTML: status=%d doc=%p",
          (int)audio_as_ttml, (void *)document);

}

int main(void)
{
    test_srt_vtt_order_and_overlap();
    test_ass_order_and_rounding();
    test_lrc_rounding();
    test_ttml_timebases();
    test_ttml_large_times();
    test_frame_timebases();
    test_missing_subtitle_rejected();
    if (failures) {
        fprintf(stderr, "subtitle_timeline_test: %d/%d checks failed\n",
                failures, checks);
        return 1;
    }
    printf("subtitle_timeline_test: %d checks passed\n", checks);
    return 0;
}
