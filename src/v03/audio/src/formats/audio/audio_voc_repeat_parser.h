#ifndef QUIREWISE_MEDIA_AUDIO_VOC_REPEAT_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_VOC_REPEAT_PARSER_H

#include "audio_voc_blocks.h"

#include <stddef.h>
#include <stdint.h>

enum { QWMEDIA_AUDIO_VOC_MAX_REPEAT_DEPTH = 16u };

typedef struct QwMediaAudioVocLoopCursor {
    size_t start_position;
    size_t end_position;
    uint32_t repeats_remaining;
} QwMediaAudioVocLoopCursor;

typedef struct QwMediaAudioVocCursor {
    size_t position;
    size_t loop_depth;
    QwMediaAudioVocLoopCursor loops[QWMEDIA_AUDIO_VOC_MAX_REPEAT_DEPTH];
} QwMediaAudioVocCursor;

int qwmedia_audio_voc_repeat_read_count(const QwMediaAudioVocBlock *block,
                                   uint32_t *additional_repeats);
int qwmedia_audio_voc_repeat_validate_end(const QwMediaAudioVocBlock *block);
int qwmedia_audio_voc_repeat_find_matching_end(const uint8_t *data,
                                          size_t size,
                                          size_t start,
                                          size_t end,
                                          size_t *matching_end);
int qwmedia_audio_voc_repeat_add_samples(uint64_t *sample_count,
                                    uint64_t segment_samples,
                                    uint32_t additional_repeats);
int qwmedia_audio_voc_repeat_cursor_start(const uint8_t *data,
                                     size_t size,
                                     size_t frame_data_end,
                                     const QwMediaAudioVocBlock *block,
                                     QwMediaAudioVocCursor *cursor);
int qwmedia_audio_voc_repeat_cursor_end(const QwMediaAudioVocBlock *block,
                                   QwMediaAudioVocCursor *cursor);

#endif
