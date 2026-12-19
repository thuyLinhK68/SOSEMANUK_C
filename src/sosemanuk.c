#include "sosemanuk.h"
#include <string.h>

int sosemanuk_init(sosemanuk_ctx *ctx, const uint8_t *key, size_t key_len,
                   const uint8_t *iv, size_t iv_len) {
    uint32_t subkeys[25][4], fsm[2];
    if (!ctx || key_setup(key,key_len,subkeys)) return -1;
    sosemanuk_ctx next={0};
    if (iv_setup(iv,iv_len,subkeys,next.state,fsm)) return -1;
    next.r1=fsm[0]; next.r2=fsm[1]; next.used=16;
    *ctx=next;
    return 0;
}
static void refill(sosemanuk_ctx *ctx) {
    uint32_t f[4],s[4],words[4];
    for (unsigned i=0;i<4;++i) {
        s[i]=ctx->state[0]; /* Save oldest word before LFSR shifts. */
        f[i]=fsm_step(&ctx->r1,&ctx->r2,ctx->state);
        lfsr_step(ctx->state);
    }
    gen_key_stream(f,s,words);
    for (unsigned i=0;i<4;++i) write_le32(ctx->buffer+4*i,words[i]);
    ctx->used=0;
}
int sosemanuk_generate(sosemanuk_ctx *ctx, uint8_t *out, size_t n) {
    if (!ctx || (n && !out) || ctx->used>16) return -1;
    for (size_t i=0;i<n;++i) {
        if (ctx->used==16) refill(ctx);
        out[i]=ctx->buffer[ctx->used++];
    }
    return 0;
}
int sosemanuk_xor(sosemanuk_ctx *ctx, const uint8_t *in, uint8_t *out, size_t n) {
    if (!ctx || (n && (!in || !out)) || ctx->used>16) return -1;
    for (size_t i=0;i<n;++i) {
        if (ctx->used==16) refill(ctx);
        out[i]=in[i]^ctx->buffer[ctx->used++];
    }
    return 0;
}
