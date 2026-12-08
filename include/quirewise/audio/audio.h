#ifndef QUIREWISE_AUDIO_AUDIO_H
#define QUIREWISE_AUDIO_AUDIO_H

/*
 * Quirewise::Audio - audio-container identification provider for v0.4.
 *
 * The restored v0.3 audio readers expose codec/sample-rate/channel metadata but
 * no document or writer model. This provider is T3/C ("only recognition"):
 * it projects the metadata into a Flow table and never decodes audio samples.
 */

#include "quirewise/core/core.h"

#ifdef __cplusplus
extern "C" {
#endif

QW_API const QwProvider *quirewise_audio_provider(void);
QW_API QwStatus quirewise_audio_register(QwError *error);

#ifdef __cplusplus
}
#endif

#endif /* QUIREWISE_AUDIO_AUDIO_H */
