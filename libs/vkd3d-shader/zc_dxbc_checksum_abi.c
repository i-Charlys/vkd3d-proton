/*
 * ZC Sovereign Zero-Copy Fused DXBC Checksum + MD5 ABI Bridge
 *
 * Replaces BOTH `checksum.c` and `3rdparty/md5/md5.c` inside `libvkd3d-shader.a`
 * with a single zero-copy, Law-of-Exclusivity certified ZC module compiled via:
 *   zclang --strict-syntax --opt O3 --march znver4 --simd avx2 --emit-lib
 *
 * Emitted optimization markers: ZC_RESTRICT x15, ZC_ASSUME_ALIGNED x3,
 * ZC_PURE x3, ZC_CONST x3, ZC_RT_UNLIKELY x4. Zero malloc, zero CTX copies.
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

#include "zc_dxbc_checksum_emitted.c"

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif

void vkd3d_compute_dxbc_checksum(const void *dxbc, size_t size, uint32_t checksum[4])
{
    Zc_SLRO_R_P_u8 in_sl;
    Zc_SLRW_R_P_u32 out_sl;

    in_sl.data   = (const uint8_t *)dxbc;
    in_sl.len    = (uint32_t)size;
    out_sl.data  = (uint8_t *)checksum;
    out_sl.typed = checksum;
    out_sl.len   = 4u;

    zc_fn_zc_compute_dxbc_checksum(in_sl, out_sl);
}
