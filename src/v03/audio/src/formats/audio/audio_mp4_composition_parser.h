#ifndef QUIREWISE_MEDIA_AUDIO_MP4_COMPOSITION_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_MP4_COMPOSITION_PARSER_H

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioMp4CompositionTable {
    const uint8_t *entries;
    size_t entry_count;
    uint8_t version;
} QwMediaAudioMp4CompositionTable;

typedef struct QwMediaAudioMp4CompositionCursor {
    size_t entry_index;
    uint32_t samples_remaining;
    int64_t current_offset;
} QwMediaAudioMp4CompositionCursor;

int qwmedia_audio_mp4_parse_composition_offsets(const uint8_t *payload,
                                           size_t payload_size,
                                           size_t sample_count,
                                           QwMediaAudioMp4CompositionTable *table);

int qwmedia_audio_mp4_composition_offsets_constant(
    const QwMediaAudioMp4CompositionTable *table,
    int64_t *out_constant_offset);

int qwmedia_audio_mp4_composition_next_offset(
    const QwMediaAudioMp4CompositionTable *table,
    QwMediaAudioMp4CompositionCursor *cursor,
    int64_t *out_offset);

#endif
