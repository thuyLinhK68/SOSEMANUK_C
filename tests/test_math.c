#include "test.h"
static int rotl_examples(void) {
    EQ(rotl32(0x923B75B5,11),0xDBADAC91); EQ(rotl32(0x12345678,8),0x34567812);
    EQ(rotl32(0x80000001,1),3); return 1;
}
static int rotl_boundaries(void) {
    EQ(rotl32(0,13),0); EQ(rotl32(0x12345678,0),0x12345678);
    EQ(rotl32(0x12345678,32),0x12345678); EQ(rotl32(UINT32_MAX,17),UINT32_MAX); return 1;
}
static int rotl_wrap(void) { EQ(rotl32(1,33),2); EQ(rotl32(0x12345678,31),0x091A2B3C); return 1; }
static int sbox_example(void) {
    uint32_t in[]={0x9A72177D,0x6E9BD691,0x92CCAD70,0x49CF5598},out[4];
    const uint32_t expected[]={0x27D82B09,0x6661ED94,0xFFAB50E4,0xD351C3E3};
    EQ(sbox(2,in,out),0); SAME(out,expected,sizeof out); return 1;
}
static int sbox_all(void) {
    const uint8_t table[8][16]={
        {3,8,15,1,10,6,5,11,14,13,4,2,7,0,9,12},
        {15,12,2,7,9,0,5,10,1,11,14,8,6,13,3,4},
        {8,6,7,9,3,12,10,15,13,1,14,4,0,11,5,2},
        {0,15,11,8,12,9,6,3,13,1,2,4,10,7,5,14},
        {1,15,8,3,12,0,11,6,2,5,4,10,9,14,7,13},
        {15,5,2,11,4,10,9,12,0,3,14,8,13,6,7,1},
        {7,2,12,5,8,4,6,11,14,9,1,15,13,3,10,0},
        {1,13,15,0,14,8,2,11,7,4,12,10,9,3,5,6}};
    for(unsigned b=0;b<8;++b) for(unsigned v=0;v<16;++v) {
        uint32_t in[4],out[4];
        for(unsigned i=0;i<4;++i) in[i]=(v>>i)&1u ? UINT32_MAX:0;
        EQ(sbox(b,in,out),0);
        for(unsigned i=0;i<4;++i) EQ(out[i], ((table[b][v]>>i)&1u) ? UINT32_MAX:0);
    } return 1;
}
static int sbox_invalid(void) {
    uint32_t x[4]={0}; EQ(sbox(8,x,x),-1); EQ(sbox(0,NULL,x),-1); EQ(sbox(0,x,NULL),-1); return 1;
}
static int lt_example(void) {
    uint32_t x[]={0x7121227F,0x16205DEE,0xE4D25B85,0xE5834051};
    const uint32_t e[]={0x5873D3D7,0x29FADFCA,0x97DB22E5,0xB776AF70};
    LT(x); SAME(x,e,sizeof x); return 1;
}
static int lt_boundary(void) {
    uint32_t x[4]={0}, z[4]={0};
    LT(x); SAME(x,z,sizeof x);
    x[0]=1; LT(x);
    const uint32_t e[]={0x100C0000,0x00004000,0x00002800,0x00800000};
    SAME(x,e,sizeof x); return 1;
}
static int lt_linear(void) {
    uint32_t a[]={0x12345678,0x9ABCDEF0,0x11223344,0x55667788};
    uint32_t b[]={0x0F0F0F0F,0xAAAAAAAA,0x33333333,0x87654321};
    uint32_t c[4]; for(unsigned i=0;i<4;++i)c[i]=a[i]^b[i];
    LT(a); LT(b); LT(c); for(unsigned i=0;i<4;++i) EQ(c[i],a[i]^b[i]); return 1;
}
static int mul_examples(void) {
    EQ(mul_alpha(0),0); EQ(mul_alpha(1),0x100); EQ(mul_alpha(0xD0A81B26),0xDA07FB91);
    EQ(mul_alpha(UINT32_MAX),0xC0AC4AEB); return 1;
}
static int div_examples(void) {
    EQ(div_alpha(0),0); EQ(div_alpha(0x100),1); EQ(div_alpha(0x6261C4B9),0x422138B7);
    EQ(div_alpha(UINT32_MAX),0xB60C5A1D); return 1;
}
static int alpha_inverse(void) {
    const uint32_t x[]={0,1,0x100,0x12345678,0xD0A81B26,0x6261C4B9,0x80000000,UINT32_MAX};
    for(size_t i=0;i<sizeof x/sizeof x[0];++i) { EQ(div_alpha(mul_alpha(x[i])),x[i]); EQ(mul_alpha(div_alpha(x[i])),x[i]); } return 1;
}
static int alpha_inverse_random(void) {
    uint32_t x=2026;
    for(unsigned i=0;i<128;++i) { x=x*UINT32_C(1664525)+UINT32_C(1013904223); EQ(div_alpha(mul_alpha(x)),x); EQ(mul_alpha(div_alpha(x)),x); } return 1;
}
static int gf8_manual(void) {
    EQ(nhan_gf8(0x80,2),0xA9); EQ(nhan_gf8(0x53,0),0); EQ(nhan_gf8(0x53,1),0x53); EQ(nhan_gf8(0x53,3),0xF5); return 1;
}
static int endian_roundtrip(void) { uint8_t x[4]; write_le32(x,0xFEDCBA98); EQ(x[0],0x98); EQ(x[3],0xFE); EQ(read_le32(x),0xFEDCBA98); return 1; }
void test_math(void) {
    RUN(rotl_examples); RUN(rotl_boundaries); RUN(rotl_wrap); RUN(sbox_example); RUN(sbox_all); RUN(sbox_invalid);
    RUN(lt_example); RUN(lt_boundary); RUN(lt_linear); RUN(mul_examples); RUN(div_examples); RUN(alpha_inverse); RUN(alpha_inverse_random); RUN(gf8_manual); RUN(endian_roundtrip);
}
