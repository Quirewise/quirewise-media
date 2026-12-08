#ifndef QUIREWISE_MEDIA_TOOL_BRIDGE_H
#define QUIREWISE_MEDIA_TOOL_BRIDGE_H

#include "quirewise/types/format.h"

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/* Stage a retained input file below .tmp/work and return its UTF-8 path. */
int qwmedia_tool_bridge_stage_memory(const char *extension,
                                const uint8_t *data,
                                size_t size,
                                char **out_path,
                                QwConvertReport *report);

/* Open a UTF-8 path using the platform's wide path API when needed. */
FILE *qwmedia_tool_bridge_open_file(const char *path, const char *mode);

#endif
