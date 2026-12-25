#ifndef CF_PLATFORM_PATH_H
#define CF_PLATFORM_PATH_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Normalize a game-data path into a safe, relative, slash-separated path.
 *
 * Accepted: "maps\\intro.bsp", "./sound//door.wav"
 * Rejected: absolute paths, drive-qualified paths, and any ".." component.
 *
 * Returns 0 on success; returns -1 for invalid input or insufficient output
 * capacity. On failure, output is set to an empty string when capacity > 0.
 *
 * This helper performs lexical normalization only; it does not access storage.
 */
int cf_path_normalize(const char *input, char *output, size_t output_capacity);

#ifdef __cplusplus
}
#endif

#endif
