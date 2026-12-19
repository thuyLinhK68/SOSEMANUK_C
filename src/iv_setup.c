#include "sosemanuk.h"
#include <string.h>

int chuyen_iv_thanh_4_tu(const uint8_t *iv, size_t len, uint32_t words[4]) {
    if (!iv || !words || len!=16) return -1;
    for (unsigned i=0;i<4;++i) words[i]=read_le32(iv+4*i);
    return 0;
}
void chay_serpent_24_vong(const uint32_t iv[4], uint32_t subkeys[25][4],
                        uint32_t y12[4], uint32_t y18[4], uint32_t y24[4]) {
    uint32_t x[4];
    memcpy(x,iv,sizeof x);
    for (unsigned r=0;r<24;++r) {
        for (unsigned i=0;i<4;++i) x[i]^=subkeys[r][i];
        sbox(r%8,x,x);
        LT(x);
        if (r==11) memcpy(y12,x,sizeof x);
        if (r==17) memcpy(y18,x,sizeof x);
    }
    for (unsigned i=0;i<4;++i) y24[i]=x[i]^subkeys[24][i];
}
int iv_setup(const uint8_t *iv, size_t len, uint32_t subkeys[25][4],
             uint32_t state[10], uint32_t fsm[2]) {
    uint32_t x[4],y12[4],y18[4],y24[4];
    if (!subkeys || !state || !fsm || chuyen_iv_thanh_4_tu(iv,len,x)) return -1;
    chay_serpent_24_vong(x,subkeys,y12,y18,y24);
    for (unsigned i=0;i<4;++i) {
        state[i]=y24[3-i]; state[6+i]=y12[3-i];
    }
    state[4]=y18[1]; state[5]=y18[3];
    fsm[0]=y18[0]; fsm[1]=y18[2];
    return 0;
}
