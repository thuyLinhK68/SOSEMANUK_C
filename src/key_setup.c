#include "sosemanuk.h"
#include <string.h>

/* Pad key with a single 1 bit (0x01) followed by zeros. */
int dem_khoa(const uint8_t *key, size_t len, uint8_t padded[32]) {
    if (!key || !padded || len<1 || len>32) return -1;
    memmove(padded,key,len);
    if (len<32) {
        padded[len]=1;
        memset(padded+len+1,0,31-len);
    }
    return 0;
}
void chia_thanh_8_tu(const uint8_t padded[32], uint32_t words[8]) {
    for (unsigned i=0; i<8; ++i) words[i]=read_le32(padded+4*i);
}
void mo_rong_khoa(const uint32_t words[8], uint32_t w[108]) {
    memmove(w,words,8*sizeof(uint32_t));
    for (unsigned i=0; i<100; ++i)
        w[i+8]=rotl32(w[i]^w[i+3]^w[i+5]^w[i+7]^UINT32_C(0x9E3779B9)^i,11);
}
void tao_25_khoa_con(const uint32_t w[108], uint32_t subkeys[25][4]) {
    for (unsigned r=0; r<25; ++r)
        sbox((11-(r%8))%8,w+8+4*r,subkeys[r]);
}
int key_setup(const uint8_t *key, size_t len, uint32_t subkeys[25][4]) {
    uint8_t padded[32]; uint32_t words[8],w[108];
    if (!subkeys || dem_khoa(key,len,padded)) return -1;
    chia_thanh_8_tu(padded,words);
    mo_rong_khoa(words,w);
    tao_25_khoa_con(w,subkeys);
    return 0;
}
