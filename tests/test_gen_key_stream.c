#include "test.h"
static int gen_manual(void) {
    uint32_t f[4]={0},s[]={1,2,3,4},o[4],e[]={1,2,3,0xFFFFFFFB};
    gen_key_stream(f,s,o); SAME(o,e,sizeof e); return 1;
}
static int gen_nonzero(void) {
    const uint32_t f[]={0x9A72177D,0x6E9BD691,0x92CCAD70,0x49CF5598};
    const uint32_t expect_s2[]={0x27D82B09,0x6661ED94,0xFFAB50E4,0xD351C3E3};
    uint32_t s[]={0x12345678,UINT32_MAX,0,1},o[4];
    gen_key_stream(f,s,o); for(unsigned i=0;i<4;++i) EQ(o[i],expect_s2[i]^s[i]); return 1;
}
static int gen_cancel(void) {
    uint32_t f[4]={0},s[]={0,0,0,UINT32_MAX},o[4],e[4]={0};
    gen_key_stream(f,s,o); SAME(o,e,sizeof e); return 1;
}
static int gen_preserve(void) {
    uint32_t f[]={1,2,3,4},s[]={5,6,7,8},o[4],a[4],b[4];
    memcpy(a,f,sizeof f); memcpy(b,s,sizeof s); gen_key_stream(f,s,o);
    SAME(f,a,sizeof a); SAME(s,b,sizeof b); return 1;
}
static int gen_first_four(void) {
    uint32_t f[4]={0},a[]={1,2,3,4,5,6},b[]={1,2,3,4},x[4],y[4];
    gen_key_stream(f,a,x); gen_key_stream(f,b,y); SAME(x,y,sizeof x); return 1;
}
void test_gen_key_stream(void) { RUN(gen_manual); RUN(gen_nonzero); RUN(gen_cancel); RUN(gen_preserve); RUN(gen_first_four); }
