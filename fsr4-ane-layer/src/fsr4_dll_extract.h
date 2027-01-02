/* SPDX-License-Identifier: MIT */
#ifndef AURORA_FSR4_ANE_FSR4_DLL_EXTRACT_H
#define AURORA_FSR4_ANE_FSR4_DLL_EXTRACT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Parse a local AMD FSR 4 PE32+ DLL (amdxcffx64.dll / amd_fidelityfx_upscaler_dx12.dll /
 * ffx_fsr4*.dll) and atomically write a validated 39-layer `.fsr4w` (`FSR4W001`) cache
 * file for `preset` (0..5) to `out_fsr4w_path`.
 *
 * Returns 0 on success or a negative errno value on failure.
 */
int fsr4_dll_extract_file_to_fsr4w(
    const char *dll_path,
    uint32_t preset,
    const char *out_fsr4w_path);

/*
 * Parse a local AMD FSR 4.1.2+ PE32+ DLL containing `Fsr4LiteInt8UpscalerModel`
 * (2-scale INT8 Lite, 16 layers / 25,008 FP16 cache elements) and atomically write
 * a validated 16-layer `.fsr4w` (`FSR4W001`) cache file for `preset` (0..5) to
 * `out_fsr4w_path`.
 *
 * Returns 0 on success or a negative errno value on failure.
 */
int fsr4_dll_extract_lite_file_to_fsr4w(
    const char *dll_path,
    uint32_t preset,
    const char *out_fsr4w_path);

/*
 * Auto-discover a loaded AMD FSR 4 DLL (via AURORA_FSR4_DLL, /proc/self/maps,
 * /proc/self/fd, or executable/game directories) and atomically populate the
 * matching `.fsr4w` cache file under `cache_dir`.
 *
 * Guarded by an internal mutex and a once-per-preset negative cache so missing
 * DLLs fail cleanly once with zero steady-state overhead.
 *
 * On success, writes the resolved `.fsr4w` path into `out_path` and returns 0.
 * Returns a negative errno value on failure.
 */
int fsr4_dll_auto_extract_to_cache(
    const char *cache_dir,
    uint64_t model_hash,
    bool has_preset,
    uint32_t preset,
    char *out_path,
    size_t out_path_size);

/*
 * Auto-discover a loaded AMD FSR 4.1.2+ DLL containing `Fsr4LiteInt8UpscalerModel`
 * and atomically populate the separate Lite `.fsr4w` cache file (`fsr4_lite_*.fsr4w`)
 * under `cache_dir`. Uses an independent negative-extraction mask so Lite misses
 * never suppress full 4.1.0 extraction.
 */
int fsr4_dll_auto_extract_lite_to_cache(
    const char *cache_dir,
    uint64_t model_hash,
    bool has_preset,
    uint32_t preset,
    char *out_path,
    size_t out_path_size);

/* Reset the internal negative-extraction cache (primarily for unit tests). */
void fsr4_dll_extract_reset_cache(void);

#ifdef __cplusplus
}
#endif

#endif /* AURORA_FSR4_ANE_FSR4_DLL_EXTRACT_H */
