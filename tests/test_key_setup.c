#include "test.h"
static const uint8_t key[]={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};
static const uint8_t group_key[]={0,0x11,0x22,0x33,0x44,0x55,0x66,0x77,0x88,0x99,0xAA,0xBB,0xCC,0xDD,0xEE,0xFF};
static int padding(void) {
    uint8_t p[32]; EQ(dem_khoa(key,16,p),0); SAME(p,key,16); EQ(p[16],1);
    for(unsigned i=17;i<32;++i) { EQ(p[i],0); } return 1;
}
static int padding_boundaries(void) {
    uint8_t k[32],p[32]; for(unsigned i=0;i<32;++i)k[i]=(uint8_t)i;
    const size_t lens[]={1,15,16,31,32};
    for(size_t j=0;j<5;++j) { size_t n=lens[j]; EQ(dem_khoa(k,n,p),0); SAME(p,k,n);
        if(n<32) { EQ(p[n],1); for(size_t i=n+1;i<32;++i) EQ(p[i],0); } } return 1;
}
static int invalid_key(void) {
    uint8_t k[33]={0},p[32]; uint32_t sub[25][4];
    EQ(dem_khoa(k,0,p),-1); EQ(dem_khoa(k,33,p),-1); EQ(key_setup(NULL,16,sub),-1);
    EQ(key_setup(k,16,NULL),-1); return 1;
}
static int eight_words(void) {
    uint8_t p[32]; for(unsigned i=0;i<32;++i)p[i]=(uint8_t)i;
    uint32_t w[8]; chia_thanh_8_tu(p,w);
    const uint32_t e[]={0x03020100,0x07060504,0x0B0A0908,0x0F0E0D0C,0x13121110,0x17161514,0x1B1A1918,0x1F1E1D1C};
    SAME(w,e,sizeof w); return 1;
}
static int expanded_words(void) {
    uint8_t p[32]; uint32_t w8[8],w[108],a[25][4],b[25][4];
    EQ(dem_khoa(key,16,p),0); chia_thanh_8_tu(p,w8); mo_rong_khoa(w8,w);
    SAME(w,w8,sizeof w8); EQ(w[8],0xDBADAC91);
    tao_25_khoa_con(w,a); EQ(key_setup(key,16,b),0); SAME(a,b,sizeof a); return 1;
}
static int key_manual_k0(void) {
    uint32_t k[25][4]; const uint32_t e[]={0xD9ACACC1,0xF4B57314,0x3225025C,0x103119D9};
    EQ(key_setup(key,16,k),0); SAME(k[0],e,sizeof e); return 1;
}
static int key_group_regression(void) {
    uint32_t k[25][4]; const uint32_t a[]={0x09D8BAF0,0x7D187FBD,0xDD4F2B57,0x7CF49C7D};
    const uint32_t b[]={0xEF48C5A6,0xA91BD5B5,0xC003118E,0x6DB4215C};
    EQ(key_setup(group_key,16,k),0); SAME(k[0],a,sizeof a); SAME(k[24],b,sizeof b); return 1;
}
void test_key_setup(void) { RUN(padding); RUN(padding_boundaries); RUN(invalid_key); RUN(eight_words); RUN(expanded_words); RUN(key_manual_k0); RUN(key_group_regression); }
