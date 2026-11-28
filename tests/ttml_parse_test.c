#include "quirewise/media/internal/subtitle.h"

#include <stdio.h>
#include <string.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "FAIL: %s at line %d\n", #condition, __LINE__); \
        return 1; \
    } \
} while (0)

static const char *TTML_DOCUMENT =
    "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    "<tt xmlns=\"http://www.w3.org/ns/ttml\" "
    "xmlns:tts=\"http://www.w3.org/ns/ttml#styling\" xml:lang=\"en\">"
    "<head><styling><style xml:id=\"s1\" tts:color=\"white\"/></styling></head>"
    "<body><div>"
    "<p begin=\"00:00:01.000\" end=\"00:00:03.500\" xml:id=\"c1\">"
    "Hello <span tts:fontStyle=\"italic\">world</span><br/>"
    "Second line &amp; more</p>"
    "<p begin=\"4s\" dur=\"1.5s\">Second cue</p>"
    "<p begin=\"00:00:10:15\" end=\"00:00:11:00\">Frame cue</p>"
    "</div></body></tt>";

static int parse(const char *text, QwMediaSubtitle **out)
{
    return (int)qwmedia_subtitle_parse(text, strlen(text),
                                  QWMEDIA_SUBTITLE_INPUT_TTML, out);
}

int main(void)
{
    QwMediaSubtitle *document = NULL;
    QwMediaSubtitleInfo info;
    QwMediaSubtitleCueView cue;

    CHECK(parse(TTML_DOCUMENT, &document) == QWMEDIA_SUBTITLE_OK);
    CHECK(document != NULL);
    memset(&info, 0, sizeof(info));
    CHECK(qwmedia_subtitle_get_info(document, &info) == QWMEDIA_SUBTITLE_OK);
    CHECK(info.input_format == QWMEDIA_SUBTITLE_INPUT_TTML);
    CHECK(info.cue_count == 3u);
    CHECK(strcmp(qwmedia_subtitle_format_name(info.input_format), "ttml") == 0);

    memset(&cue, 0, sizeof(cue));
    CHECK(qwmedia_subtitle_get_cue(document, 0u, &cue) == QWMEDIA_SUBTITLE_OK);
    CHECK(cue.start_milliseconds == 1000u);
    CHECK(cue.end_milliseconds == 3500u);
    CHECK(cue.end_time_explicit == 1);
    CHECK(cue.identifier_size == 2u && memcmp(cue.identifier, "c1", 2u) == 0);
    CHECK(cue.text_size == strlen("Hello world\nSecond line & more"));
    CHECK(memcmp(cue.text, "Hello world\nSecond line & more", cue.text_size) == 0);

    memset(&cue, 0, sizeof(cue));
    CHECK(qwmedia_subtitle_get_cue(document, 1u, &cue) == QWMEDIA_SUBTITLE_OK);
    CHECK(cue.start_milliseconds == 4000u);
    CHECK(cue.end_milliseconds == 5500u);
    CHECK(cue.text_size == strlen("Second cue"));
    CHECK(memcmp(cue.text, "Second cue", cue.text_size) == 0);

    /* 15 frames at the default 30 fps is 500 ms. */
    memset(&cue, 0, sizeof(cue));
    CHECK(qwmedia_subtitle_get_cue(document, 2u, &cue) == QWMEDIA_SUBTITLE_OK);
    CHECK(cue.start_milliseconds == 10500u);
    CHECK(cue.end_milliseconds == 11000u);
    qwmedia_subtitle_free(document);

    /* Malformed timing must be rejected as a format error, not accepted. */
    CHECK(parse("<tt><body><div><p begin=\"nope\">Bad</p></div></body></tt>",
                &document) == QWMEDIA_SUBTITLE_FORMAT_ERROR);
    CHECK(document == NULL);
    CHECK(parse("<tt><body><div><p begin=\"1s\">No end</p></div></body></tt>",
                &document) == QWMEDIA_SUBTITLE_FORMAT_ERROR);
    CHECK(document == NULL);

    /* A non-TTML XML document is unsupported rather than a format error. */
    CHECK(parse("<html><body><p>Not TTML</p></body></html>",
                &document) == QWMEDIA_SUBTITLE_UNSUPPORTED);
    CHECK(document == NULL);

    /* No cues at all is a format error. */
    CHECK(parse("<tt xmlns=\"http://www.w3.org/ns/ttml\"><body/></tt>",
                &document) == QWMEDIA_SUBTITLE_FORMAT_ERROR);
    CHECK(document == NULL);

    printf("TTML parse: 3 cues, span/br/entity/frames handled\n");
    return 0;
}
