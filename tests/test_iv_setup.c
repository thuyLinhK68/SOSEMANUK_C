#include "test.h"
static const uint8_t seq[]={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};
static const uint8_t iv1[]={0,0x11,0x22,0x33,0x44,0x55,0x66,0x77,0x88,0x99,0xaa,0xbb,0xcc,0xdd,0xee,0xff};
static int iv_endian(void) {
    uint32_t w[4]; const uint32_t e[]={0x03020100,0x07060504,0x0B0A0908,0x0F0E0D0C};
    EQ(chuyen_iv_thanh_4_tu(seq,16,w),0); SAME(w,e,sizeof w); return 1;
}
static int invalid_iv(void) {
    uint8_t iv[17]={0}; uint32_t w[4], k[25][4],s[10],r[2];
    EQ(chuyen_iv_thanh_4_tu(iv,15,w),-1); EQ(chuyen_iv_thanh_4_tu(iv,17,w),-1);
    EQ(chuyen_iv_thanh_4_tu(NULL,16,w),-1); EQ(key_setup(seq,16,k),0);
    EQ(iv_setup(iv,15,k,s,r),-1); return 1;
}
static int iv_group_manual(void) {
    uint32_t k[25][4],s[10],r[2];
    const uint32_t er[]={0x57DD3BD8,0xE290B929};
    const uint32_t es[]={0xD0A81B26,0x4AFA6C81,0xD5789294,0x6261C4B9};
    EQ(key_setup(seq,16,k),0); EQ(iv_setup(iv1,16,k,s,r),0);
    SAME(r,er,sizeof er); SAME(s,es,sizeof es); return 1;
}
static int iv_group_regression(void) {
    uint32_t k[25][4],s[10],r[2];
    const uint8_t iv[]={0x88,0x99,0xaa,0xbb,0xcc,0xdd,0xee,0xff,0,0x11,0x22,0x33,0x44,0x55,0x66,0x77};
    const uint32_t er[]={0x9AB17002,0x101D095B};
    const uint32_t es[]={0xB3A3B696,0x4F9F2596,0x21A53B2B,0x1BFABB41,0xCEC69B9B,0xDBA99A9F,0x6076C06F,0xC0AE3CD2,0xABB5043B,0xA93D885C};
    EQ(key_setup(iv1,16,k),0); EQ(iv_setup(iv,16,k,s,r),0);
    SAME(r,er,sizeof er); SAME(s,es,sizeof es); return 1;
}
static int serpent_and_mapping(void) {
    uint32_t k[25][4],s[10],r[2],x[4],a[4],b[4],c[4];
    EQ(key_setup(seq,16,k),0); EQ(chuyen_iv_thanh_4_tu(iv1,16,x),0);
    chay_serpent_24_vong(x,k,a,b,c); EQ(iv_setup(iv1,16,k,s,r),0);
    for(unsigned i=0;i<4;++i) { EQ(s[i],c[3-i]); EQ(s[6+i],a[3-i]); }
    EQ(s[4],b[1]); EQ(s[5],b[3]); EQ(r[0],b[0]); EQ(r[1],b[2]); return 1;
}
static int iv_python_snapshot_state(void) {
    const uint8_t key[]={0xA7,0xC0,0x83,0xFE,0xB7};
    const uint32_t es[]={0x2FAF455D,0x80D3E080,0x4B328E0B,0xE567585A,0xAD57DCB8,0xF9A0DE90,0x442E6DF7,0x038FB10F,0x63175EC3,0x7542A0D5};
    uint32_t k[25][4],s[10],r[2]; EQ(key_setup(key,5,k),0); EQ(iv_setup(iv1,16,k,s,r),0);
    SAME(s,es,sizeof es); EQ(r[0],0x2F98BBB2); EQ(r[1],0xA464FCDA); return 1;
}
void test_iv_setup(void) { RUN(iv_endian); RUN(invalid_iv); RUN(iv_group_manual); RUN(iv_group_regression); RUN(serpent_and_mapping); RUN(iv_python_snapshot_state); }
