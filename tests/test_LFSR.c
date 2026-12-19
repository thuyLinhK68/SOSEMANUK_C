#include "test.h"
static int group_vector(void) {
    uint32_t s[]={0x12345678,0x23456789,0x3456789A,0x456789AB,0x56789ABC,0x6789ABCD,0x789ABCDE,0x89ABCDEF,0x9ABCDEF0,0xABCDEF01};
    uint32_t old[10]; memcpy(old,s,sizeof s); EQ(lfsr_step(s),0xA5035046);
    SAME(s,old+1,9*sizeof(uint32_t)); EQ(s[9],0xA5035046); return 1;
}
static int manual_vector(void) {
    uint32_t s[]={1,2,3,0x100,5,6,7,8,9,10},e[]={2,3,0x100,5,6,7,8,9,10,0x10B};
    EQ(lfsr_step(s),0x10B); SAME(s,e,sizeof s); return 1;
}
static int zero_state(void) { uint32_t s[10]={0},e[10]={0}; EQ(lfsr_step(s),0); SAME(s,e,sizeof s); return 1; }
static int many_steps(void) {
    uint32_t s[10],old[10],x=2026;
    for(unsigned i=0;i<10;++i) { x=x*UINT32_C(1664525)+UINT32_C(1013904223); s[i]=x; }
    for(unsigned j=0;j<100;++j) { memcpy(old,s,sizeof s); uint32_t n=lfsr_step(s);
        SAME(s,old+1,9*sizeof(uint32_t)); EQ(s[9],n); } return 1;
}
void test_LFSR(void) { RUN(group_vector); RUN(manual_vector); RUN(zero_state); RUN(many_steps); }
