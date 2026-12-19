#ifndef NCM_METADATA_H
#define NCM_METADATA_H

/* NCM container metadata and payload decoding. */

#include <stddef.h>
#include <stdint.h>

#include "encrypted_music_shared.h"

enum {
    NCM_HEADER_SIZE = 10,
    NCM_MAX_METADATA_SIZE = 4 * 1024 * 1024
};

typedef struct QwNcmMetadata {
    char *title;
    char *artist;
    char *album;
    const uint8_t *cover_data;
    size_t cover_size;
} QwNcmMetadata;

QW_MEDIA_LOCAL int valid_ncm(const void *data, size_t size);
QW_MEDIA_LOCAL void ncm_metadata_clear(QwNcmMetadata *metadata);
#if !defined(QUIREWISE_MEDIA_ENCRYPTED_MUSIC_PARSER_ONLY)
QW_MEDIA_LOCAL int ncm_read_metadata(const uint8_t *input, size_t size,
                                     QwNcmMetadata *metadata);
#endif
QW_MEDIA_LOCAL int ncm_decrypt(const uint8_t *input, size_t size,
                               uint8_t **out, size_t *out_size,
                               QwNcmMetadata *metadata,
                               QwConvertReport *report);

#endif /* NCM_METADATA_H */
