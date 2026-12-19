#ifndef SOSEMANUK_H
#define SOSEMANUK_H
#include <stdint.h>
#include <stddef.h>

/* Return 0 on success, -1 on invalid input for int-returning functions.
 * Fixed-size array arguments must point to at least the specified number
 * of elements. All words are unsigned 32-bit.
 */
uint32_t rotl32(uint32_t x, unsigned n);
uint8_t nhan_gf8(uint8_t a, uint8_t b);
uint32_t mul_alpha(uint32_t x);
uint32_t div_alpha(uint32_t x);
uint32_t read_le32(const uint8_t b[4]);
void write_le32(uint8_t b[4], uint32_t x);
int sbox(unsigned index, const uint32_t in[4], uint32_t out[4]);
void LT(uint32_t x[4]);

int dem_khoa(const uint8_t *key, size_t len, uint8_t padded[32]);
void chia_thanh_8_tu(const uint8_t padded[32], uint32_t words[8]);
void mo_rong_khoa(const uint32_t words[8], uint32_t w[108]);
void tao_25_khoa_con(const uint32_t w[108], uint32_t subkeys[25][4]);
int key_setup(const uint8_t *key, size_t len, uint32_t subkeys[25][4]);

int chuyen_iv_thanh_4_tu(const uint8_t *iv, size_t len, uint32_t words[4]);
void chay_serpent_24_vong(const uint32_t iv[4], uint32_t subkeys[25][4],
                        uint32_t y12[4], uint32_t y18[4], uint32_t y24[4]);
int iv_setup(const uint8_t *iv, size_t len, uint32_t subkeys[25][4],
             uint32_t state[10], uint32_t fsm[2]);

uint32_t lfsr_step(uint32_t s[10]);
uint32_t mux(uint32_t control, uint32_t x, uint32_t y);
uint32_t trans(uint32_t x);
uint32_t fsm_step(uint32_t *r1, uint32_t *r2, const uint32_t s[10]);
void gen_key_stream(const uint32_t f[4], const uint32_t dropped[4], uint32_t out[4]);

typedef struct {
    uint32_t state[10], r1, r2;
    uint8_t buffer[16];
    size_t used;
} sosemanuk_ctx;

/* Initialize once with key (1..32 bytes) and IV (16 bytes).
 * Read arbitrary byte counts; unused bytes are retained in the context.
 * XOR supports exact in-place operation (in==out), not partial overlap.
 */
int sosemanuk_init(sosemanuk_ctx *ctx, const uint8_t *key, size_t key_len,
                   const uint8_t *iv, size_t iv_len);
int sosemanuk_generate(sosemanuk_ctx *ctx, uint8_t *out, size_t n);
int sosemanuk_xor(sosemanuk_ctx *ctx, const uint8_t *in, uint8_t *out, size_t n);
#endif
