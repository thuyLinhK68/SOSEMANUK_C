#include "sosemanuk.h"
#include <string.h>

/* s[0] is the oldest word. Return the newly inserted word. */
uint32_t lfsr_step(uint32_t s[10]) {
    uint32_t new_word=s[9]^div_alpha(s[3])^mul_alpha(s[0]);
    memmove(s,s+1,9*sizeof(uint32_t));
    s[9]=new_word;
    return new_word;
}
