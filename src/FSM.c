#include "sosemanuk.h"

uint32_t mux(uint32_t control, uint32_t x, uint32_t y) {
    return (control&1u) ? x^y : x;
}
uint32_t trans(uint32_t x) {
    return rotl32(x*UINT32_C(0x54655307),7);
}
uint32_t fsm_step(uint32_t *r1, uint32_t *r2, const uint32_t s[10]) {
    uint32_t new_r1=*r2+mux(*r1,s[1],s[8]);
    uint32_t new_r2=trans(*r1);
    *r1=new_r1; *r2=new_r2;
    return (s[9]+new_r1)^new_r2;
}
