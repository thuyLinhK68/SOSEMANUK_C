#include "sosemanuk.h"

void gen_key_stream(const uint32_t f[4], const uint32_t dropped[4], uint32_t out[4]) {
    uint32_t y[4];
    sbox(2,f,y);
    for (unsigned i=0;i<4;++i) out[i]=y[i]^dropped[i];
}
