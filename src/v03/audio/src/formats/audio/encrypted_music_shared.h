#ifndef ENCRYPTED_MUSIC_SHARED_H
#define ENCRYPTED_MUSIC_SHARED_H

/* Shared conversion primitives for the encrypted-music reader: base64 and TEA
 * CBC decoding, result ownership handoff, report notes and secure wiping. */

#include <stddef.h>
#include <stdint.h>

#include "audio_backend.h"

#if defined(__GNUC__) && !defined(_WIN32)
#define QW_MEDIA_LOCAL __attribute__((visibility("hidden")))
#else
#define QW_MEDIA_LOCAL
#endif

QW_MEDIA_LOCAL void set_note(QwConvertReport *report, const char *note);
QW_MEDIA_LOCAL int set_output(uint8_t *data, size_t size, uint8_t **out,
                              size_t *out_size);
QW_MEDIA_LOCAL void audio_secure_zero(void *memory, size_t size);
QW_MEDIA_LOCAL int base64_value(unsigned char ch);
QW_MEDIA_LOCAL int base64_decode(const uint8_t *text, size_t size,
                                 uint8_t **out, size_t *out_size);
QW_MEDIA_LOCAL int tea_cbc_decrypt(const uint8_t *input, size_t size,
                                   const uint8_t key[16], uint8_t **out,
                                   size_t *out_size);

#endif /* ENCRYPTED_MUSIC_SHARED_H */
