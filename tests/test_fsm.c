#include "test.h"
static int mux_even(void) { EQ(mux(0,3,4),3); EQ(mux(2,3,4),3); EQ(mux(0xfffffffe,3,4),3); return 1; }
static int mux_odd(void) { EQ(mux(1,3,4),7); EQ(mux(3,3,4),7); EQ(mux(UINT32_MAX,3,4),7); return 1; }
static int trans_manual(void) { EQ(trans(0),0); EQ(trans(1),0x32A983AA); EQ(trans(2),0x65530754); return 1; }
static int fsm_odd(void) {
    uint32_t s[]={0,3,0,0,0,0,0,0,4,5},old[10],r1=1,r2=2;
    memcpy(old,s,sizeof s); EQ(fsm_step(&r1,&r2,s),0x32A983A4); EQ(r1,9); EQ(r2,0x32A983AA);
    SAME(s,old,sizeof s); return 1;
}
static int fsm_even(void) {
    uint32_t s[]={0,3,0,0,0,0,0,0,4,5},r1=2,r2=2;
    EQ(fsm_step(&r1,&r2,s),0x6553075E); EQ(r1,5); EQ(r2,0x65530754); return 1;
}
static int fsm_overflow(void) {
    uint32_t s[10]={0},r1=0,r2=UINT32_MAX; s[1]=2; s[9]=UINT32_MAX;
    EQ(fsm_step(&r1,&r2,s),0); EQ(r1,1); EQ(r2,0); return 1;
}
void test_fsm(void) { RUN(mux_even); RUN(mux_odd); RUN(trans_manual); RUN(fsm_odd); RUN(fsm_even); RUN(fsm_overflow); }
