/*
 * Subtitle writer tests: one parsed SRT cue list is written in every target
 * format, the bytes are checked for the expected marker, and formats with a
 * parser are re-read to confirm the cue text survives.
 */

#include <quirewise/media/internal/subtitle.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void fail(const char *message)
{
    fprintf(stderr, "FAIL: %s\n", message);
    exit(1);
}

static int contains(const uint8_t *data, size_t size, const char *needle)
{
    size_t needle_size = strlen(needle);
    size_t index;

    if (needle_size > size) return 0;
    for (index = 0u; index + needle_size <= size; ++index) {
        if (memcmp(data + index, needle, needle_size) == 0) return 1;
    }
    return 0;
}

int main(void)
{
    static const char srt_text[] =
        "1\n"
        "00:00:01,000 --> 00:00:03,500\n"
        "Hello, world!\n"
        "\n"
        "2\n"
        "00:00:04,000 --> 00:00:06,000\n"
        "Second cue\n";
    static const struct {
        QwOutputFormat output;
        QwMediaSubtitleInputFormat reparse;
        const char *marker;
    } cases[] = {
        { QW_FORMAT_SRT, QWMEDIA_SUBTITLE_INPUT_SRT, "Hello, world!" },
        { QW_FORMAT_VTT, QWMEDIA_SUBTITLE_INPUT_VTT, "WEBVTT" },
        { QW_FORMAT_LRC, QWMEDIA_SUBTITLE_INPUT_LRC, "Hello, world!" },
        { QW_FORMAT_SUB, QWMEDIA_SUBTITLE_INPUT_MICRODVD, "Hello, world!" },
        { QW_FORMAT_ASS, QWMEDIA_SUBTITLE_INPUT_ASS, "Dialogue:" },
        { QW_FORMAT_SSA, QWMEDIA_SUBTITLE_INPUT_SSA, "Dialogue:" },
        { QW_FORMAT_SAMI, QWMEDIA_SUBTITLE_INPUT_SAMI, "Hello, world!" },
        { QW_FORMAT_SCC, QWMEDIA_SUBTITLE_INPUT_SCC, "Scenarist_SCC" }
    };
    QwMediaSubtitle *document = NULL;
    QwMediaSubtitleInfo info;
    size_t index;

    memset(&info, 0, sizeof(info));
    if (qwmedia_subtitle_parse(srt_text, strlen(srt_text), QWMEDIA_SUBTITLE_INPUT_SRT,
                          &document) != QWMEDIA_SUBTITLE_OK ||
        !document)
        fail("SRT parse failed");
    if (qwmedia_subtitle_get_info(document, &info) != QWMEDIA_SUBTITLE_OK ||
        info.cue_count != 2u)
        fail("SRT cue count mismatch");

    for (index = 0u; index < sizeof(cases) / sizeof(cases[0]); ++index) {
        QwConvertReport report;
        uint8_t *output = NULL;
        size_t output_size = 0u;

        memset(&report, 0, sizeof(report));
        if (qwmedia_subtitle_write(document, cases[index].output, NULL, &output,
                              &output_size, &report) != QWMEDIA_SUBTITLE_OK ||
            !output || !output_size) {
            fprintf(stderr, "FAIL: %s writer (%s)\n",
                    qwmedia_subtitle_format_name(cases[index].reparse),
                    report.note);
            exit(1);
        }
        if (!contains(output, output_size, cases[index].marker))
            fail("writer output lost the cue text");
        if (cases[index].reparse != QWMEDIA_SUBTITLE_INPUT_TTML) {
            QwMediaSubtitle *round = NULL;
            QwMediaSubtitleInfo round_info;

            memset(&round_info, 0, sizeof(round_info));
            if (qwmedia_subtitle_parse(output, output_size, cases[index].reparse,
                                  &round) != QWMEDIA_SUBTITLE_OK ||
                !round)
                fail("writer output did not parse again");
            if (qwmedia_subtitle_get_info(round, &round_info) != QWMEDIA_SUBTITLE_OK ||
                round_info.cue_count != 2u)
                fail("re-read cue count mismatch");
            qwmedia_subtitle_free(round);
        }
        qwmedia_subtitle_buffer_free(output);
    }

    {
        QwConvertReport report;
        uint8_t *output = (uint8_t *)1;
        size_t output_size = 123u;

        memset(&report, 0, sizeof(report));
        if (qwmedia_subtitle_write(document, QW_FORMAT_PDF, NULL, &output,
                              &output_size, &report) !=
            QWMEDIA_SUBTITLE_UNSUPPORTED)
            fail("PDF target was accepted");
        if (output || output_size) fail("unsupported target produced output");
    }

    if (qwmedia_subtitle_write(NULL, QW_FORMAT_SRT, NULL, NULL, NULL, NULL) !=
        QWMEDIA_SUBTITLE_INVALID_ARGUMENT)
        fail("NULL arguments were accepted");
    qwmedia_subtitle_buffer_free(NULL);
    qwmedia_subtitle_free(document);
    puts("Quirewise subtitle writer tests passed");
    return 0;
}
