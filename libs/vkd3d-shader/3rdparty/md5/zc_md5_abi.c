/*
 * ZC Sovereign ABI Bridge for vkd3d-proton MD5 (DXBC Shader Checksum)
 *
 * Wraps the 100% Zero-Raw, Law-of-Exclusivity certified ISO C11 emitted by `zclang`
 * from `zc_lifted/vkd3d-shader/3rdparty/md5/md5.zc` into vkd3d-proton's exact
 * `MD5_Init` / `MD5_Update` / `MD5_Final` ABI (`md5.h`).
 */

#include <stdint.h>
#include <string.h>

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wdeclaration-after-statement"
#endif

#include "zc_md5_emitted.c"

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif

/* Exact binary layout of vkd3d-proton's `md5.h` MD5_CTX (preserved 100% ABI-compatible). */
typedef struct vkd3d_md5_ctx_abi {
    unsigned int lo, hi;
    unsigned int a, b, c, d;
    unsigned char buffer[64];
    unsigned int block[16];
} vkd3d_md5_ctx_abi;

static inline void abi_to_zc(const vkd3d_md5_ctx_abi *src, ZcStruct_MD5_CTX *dst)
{
    dst->lo = src->lo;
    dst->hi = src->hi;
    dst->a  = src->a;
    dst->b  = src->b;
    dst->c  = src->c;
    dst->d  = src->d;
    memcpy(dst->buffer.data, src->buffer, 64);
    memcpy(dst->block.data, src->block, sizeof(src->block));
}

static inline void zc_to_abi(const ZcStruct_MD5_CTX *src, vkd3d_md5_ctx_abi *dst)
{
    dst->lo = src->lo;
    dst->hi = src->hi;
    dst->a  = src->a;
    dst->b  = src->b;
    dst->c  = src->c;
    dst->d  = src->d;
    memcpy(dst->buffer, src->buffer.data, 64);
    memcpy(dst->block, src->block.data, sizeof(dst->block));
}

void MD5_Init(vkd3d_md5_ctx_abi *ctx)
{
    ZcStruct_MD5_CTX zc;
    memset(&zc, 0, sizeof(zc));
    zc_fn_zc_md5_init(&zc);
    zc_to_abi(&zc, ctx);
}

void MD5_Update(vkd3d_md5_ctx_abi *ctx, const void *data, unsigned long size)
{
    ZcStruct_MD5_CTX zc;
    Zc_SLRO_R_P_u8 sl;
    abi_to_zc(ctx, &zc);
    sl.data = (const uint8_t *)data;
    sl.len  = (uint32_t)size;
    zc_fn_zc_md5_update(&zc, sl, (uint64_t)size);
    zc_to_abi(&zc, ctx);
}

void MD5_Final(unsigned char *result, vkd3d_md5_ctx_abi *ctx)
{
    ZcStruct_MD5_CTX zc;
    Zc_SLRW_R_P_u8 out;
    abi_to_zc(ctx, &zc);
    out.data = (uint8_t *)result;
    out.len  = 16u;
    zc_fn_zc_md5_final(out, &zc);
    zc_to_abi(&zc, ctx);
}
