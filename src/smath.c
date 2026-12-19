#include "sosemanuk.h"

/* ROTL: avoid shifting by 32 (undefined behavior in C). */
uint32_t rotl32(uint32_t x, unsigned n) {
    n %= 32;
    return n ? (x << n) | (x >> (32-n)) : x;
}

uint32_t read_le32(const uint8_t b[4]) {
    return (uint32_t)b[0] | ((uint32_t)b[1]<<8) |
           ((uint32_t)b[2]<<16) | ((uint32_t)b[3]<<24);
}
void write_le32(uint8_t b[4], uint32_t x) {
    for (unsigned i=0; i<4; ++i) b[i]=(uint8_t)(x>>(8*i));
}

static const uint8_t boxes[8][16] = {
    {3,8,15,1,10,6,5,11,14,13,4,2,7,0,9,12},
    {15,12,2,7,9,0,5,10,1,11,14,8,6,13,3,4},
    {8,6,7,9,3,12,10,15,13,1,14,4,0,11,5,2},
    {0,15,11,8,12,9,6,3,13,1,2,4,10,7,5,14},
    {1,15,8,3,12,0,11,6,2,5,4,10,9,14,7,13},
    {15,5,2,11,4,10,9,12,0,3,14,8,13,6,7,1},
    {7,2,12,5,8,4,6,11,14,9,1,15,13,3,10,0},
    {1,13,15,0,14,8,2,11,7,4,12,10,9,3,5,6}
};
int sbox(unsigned index, const uint32_t in[4], uint32_t out[4]) {
    if (index>=8 || !in || !out) return -1;
    uint32_t result[4]={0};
    for (unsigned bit=0; bit<32; ++bit) {
        unsigned v=0;
        for (unsigned i=0; i<4; ++i) v |= ((in[i]>>bit)&1u)<<i;
        unsigned y=boxes[index][v];
        for (unsigned i=0; i<4; ++i) result[i] |= (uint32_t)((y>>i)&1u)<<bit;
    }
    for (unsigned i=0;i<4;++i) out[i]=result[i];
    return 0;
}
void LT(uint32_t x[4]) {
    uint32_t a=rotl32(x[0],13), b=x[1], c=rotl32(x[2],3), d=x[3];
    b ^= a ^ c; d ^= c ^ (a<<3);
    b=rotl32(b,1); d=rotl32(d,7);
    a ^= b ^ d; c ^= d ^ (b<<7);
    x[0]=rotl32(a,5); x[1]=b; x[2]=rotl32(c,22); x[3]=d;
}
uint8_t nhan_gf8(uint8_t a, uint8_t b) {
    uint8_t result=0;
    for (unsigned i=0; i<8; ++i) {
        if (b&1u) result ^= a;
        unsigned high=a&0x80u;
        a=(uint8_t)((unsigned)a<<1);
        if (high) a ^= 0xA9u;
        b=(uint8_t)(b>>1);
    }
    return result;
}
uint32_t mul_alpha(uint32_t x) {
    uint8_t b=(uint8_t)(x>>24);
    uint32_t r=((uint32_t)nhan_gf8(b,0xE1)<<24) |
               ((uint32_t)nhan_gf8(b,0x9F)<<16) |
               ((uint32_t)nhan_gf8(b,0xCF)<<8) | nhan_gf8(b,0x13);
    return (x<<8)^r;
}
uint32_t div_alpha(uint32_t x) {
    uint8_t b=(uint8_t)x;
    uint32_t r=((uint32_t)nhan_gf8(b,0x18)<<24) |
               ((uint32_t)nhan_gf8(b,0x0F)<<16) |
               ((uint32_t)nhan_gf8(b,0x40)<<8) | nhan_gf8(b,0xCD);
    return (x>>8)^r;
}
