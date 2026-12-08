#ifndef QUIREWISE_SUBTITLE_SUBTITLE_H
#define QUIREWISE_SUBTITLE_SUBTITLE_H

/*
 * Quirewise::Subtitle - timed-text provider for the v0.4 contract.
 *
 * The implementation bridges the restored v0.3 subtitle codec. It is a T2/B
 * provider: cues are projected into the Flow view as timestamped paragraphs,
 * and written back through the legacy cue writers. No third-party runtime is
 * used.
 */

#include "quirewise/core/core.h"

#ifdef __cplusplus
extern "C" {
#endif

QW_API const QwProvider *quirewise_subtitle_provider(void);
QW_API QwStatus quirewise_subtitle_register(QwError *error);

#ifdef __cplusplus
}
#endif

#endif /* QUIREWISE_SUBTITLE_SUBTITLE_H */
