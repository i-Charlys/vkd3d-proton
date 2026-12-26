/*
 * ZC Sovereign Hot-Path Kernels ABI Bridge for libvkd3d-proton.a
 *
 * Wraps AARA-verified, zero-malloc, zero-unsafe pure ZC kernels compiled via:
 *   zclang --strict-syntax --opt O3 --march znver4 --simd avx2 --emit-lib
 *
 * Emitted optimization markers: ZC_RESTRICT x7, ZC_PURE x3, ZC_CONST x3.
 */

#include <stddef.h>
#include <stdint.h>

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wdeclaration-after-statement"
#endif

#include "zc_vkd3d_hot_emitted.c"

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif

uint32_t vkd3d_zc_hash_bytes(const void *data, size_t size)
{
    Zc_SLRO_R_P_u8 in_sl;

    in_sl.data = (const uint8_t *)data;
    in_sl.len  = (uint32_t)size;
    return zc_fn_zc_hash_bytes_fast(in_sl, (uint64_t)size);
}

int64_t vkd3d_zc_va_bsearch_range(const uint64_t *va_starts, const uint64_t *va_ends,
        size_t count, uint64_t va)
{
    Zc_SLRO_R_P_u64 starts_sl;
    Zc_SLRO_R_P_u64 ends_sl;

    starts_sl.data  = (const uint8_t *)va_starts;
    starts_sl.typed = va_starts;
    starts_sl.len   = (uint32_t)count;

    ends_sl.data  = (const uint8_t *)va_ends;
    ends_sl.typed = va_ends;
    ends_sl.len   = (uint32_t)count;

    return zc_fn_zc_va_bsearch_range(starts_sl, ends_sl, (uint64_t)count, va);
}
