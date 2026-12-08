#include "ncm_crypto.h"

#include "quirewise/crypto/crypto.h"

int qwmedia_audio_ncm_decrypt_aes_ecb(uint8_t *data, size_t size,
                                 const uint8_t key[16])
{
    return qwcrypto_aes128_ecb_decrypt(key, data, size) == QW_STATUS_OK;
}
