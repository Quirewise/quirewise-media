#ifndef QUIREWISE_MEDIA_AUDIO_MATROSKA_ADDITION_MAPPING_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_MATROSKA_ADDITION_MAPPING_PARSER_H

#include <stddef.h>
#include <stdint.h>

typedef struct QwMediaAudioMatroskaAdditionMapping {
    uint64_t block_add_id_type;
    uint64_t block_add_id_value;
    int has_block_add_id_value;
} QwMediaAudioMatroskaAdditionMapping;

/* Parses one BlockAdditionMapping payload. */
int qwmedia_audio_matroska_addition_mapping_parse(const uint8_t *data,
                                            size_t size,
                                            QwMediaAudioMatroskaAdditionMapping *mapping);

#endif
