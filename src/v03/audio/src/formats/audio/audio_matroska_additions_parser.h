#ifndef QUIREWISE_MEDIA_AUDIO_MATROSKA_ADDITIONS_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_MATROSKA_ADDITIONS_PARSER_H

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioMatroskaBlockAddition {
    const uint8_t *data;
    size_t size;
    uint64_t id;
} QwMediaAudioMatroskaBlockAddition;

enum { QWMEDIA_AUDIO_MATROSKA_MAX_BLOCK_ADDITIONS = 16u };

typedef struct QwMediaAudioMatroskaBlockAdditions {
    size_t count;
    QwMediaAudioMatroskaBlockAddition items[
        QWMEDIA_AUDIO_MATROSKA_MAX_BLOCK_ADDITIONS];
} QwMediaAudioMatroskaBlockAdditions;

/* Parses one BlockAdditions payload and exposes its BlockMore values. */
int qwmedia_audio_matroska_additions_parse(
        const uint8_t *data,
        size_t size,
        QwMediaAudioMatroskaBlockAdditions *additions);

#endif
