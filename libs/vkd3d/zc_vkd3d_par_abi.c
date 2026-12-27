/*
 * ZC Sovereign Pure-ZC `par for` Parallel ABI Bridge for libvkd3d-proton.a
 *
 * Wraps AARA + Law-of-Exclusivity verified `par for` kernels compiled via:
 *   zclang --strict-syntax --opt O3 --march znver4 --simd avx2 --emit-lib
 *
 * Emitted markers: zc_par_dispatch_4 x4, ZC_RESTRICT x19, ZC_PURE x3.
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
#pragma GCC diagnostic ignored "-Wmissing-prototypes"
#endif

#include "zc_vkd3d_par_emitted.c"

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif

uint64_t vkd3d_zc_copy_desc_16_16_4(
        uint64_t *dst_va, const uint64_t *src_va,
        void *dst_view, const void *src_view,
        void *dst_types, const void *src_types,
        size_t count);

uint64_t vkd3d_zc_par_hash_batch(const uint64_t *keys, uint32_t *out_hashes, size_t count);

uint64_t vkd3d_zc_copy_desc_16_16_4(
        uint64_t *dst_va, const uint64_t *src_va,
        void *dst_view, const void *src_view,
        void *dst_types, const void *src_types,
        size_t count)
{
    Zc_SLRW_R_P_u64 sl_dst_va, sl_dst_view, sl_dst_types;
    Zc_SLRO_R_P_u64 sl_src_va, sl_src_view, sl_src_types;

    sl_dst_va.data     = (uint8_t *)dst_va;
    sl_dst_va.typed    = dst_va;
    sl_dst_va.len      = (uint32_t)count;

    sl_src_va.data     = (const uint8_t *)src_va;
    sl_src_va.typed    = src_va;
    sl_src_va.len      = (uint32_t)count;

    sl_dst_view.data   = (uint8_t *)dst_view;
    sl_dst_view.typed  = (uint64_t *)dst_view;
    sl_dst_view.len    = (uint32_t)(count * 2u);

    sl_src_view.data   = (const uint8_t *)src_view;
    sl_src_view.typed  = (const uint64_t *)src_view;
    sl_src_view.len    = (uint32_t)(count * 2u);

    sl_dst_types.data  = (uint8_t *)dst_types;
    sl_dst_types.typed = (uint64_t *)dst_types;
    sl_dst_types.len   = (uint32_t)count;

    sl_src_types.data  = (const uint8_t *)src_types;
    sl_src_types.typed = (const uint64_t *)src_types;
    sl_src_types.len   = (uint32_t)count;

    return zc_fn_zc_copy_desc_16_16_4_fast(
            sl_dst_va, sl_src_va,
            sl_dst_view, sl_src_view,
            sl_dst_types, sl_src_types,
            (uint64_t)count);
}

uint64_t vkd3d_zc_par_hash_batch(const uint64_t *keys, uint32_t *out_hashes, size_t count)
{
    Zc_SLRO_R_P_u64 sl_keys;
    Zc_SLRW_R_P_u32 sl_out;

    sl_keys.data  = (const uint8_t *)keys;
    sl_keys.typed = keys;
    sl_keys.len   = (uint32_t)count;

    sl_out.data   = (uint8_t *)out_hashes;
    sl_out.typed  = out_hashes;
    sl_out.len    = (uint32_t)count;

    return zc_fn_zc_par_hash_batch_u64(sl_keys, sl_out, (uint64_t)count);
}
