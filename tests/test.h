#ifndef SOSEMANUK_TEST_H
#define SOSEMANUK_TEST_H
#include "sosemanuk.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
extern unsigned total, failed;
#define CHECK(expr) do { if (!(expr)) { fprintf(stderr,"    %s:%d: %s\n",__FILE__,__LINE__,#expr); return 0; } } while(0)
#define EQ(a,b) CHECK((a)==(b))
#define SAME(a,b,n) CHECK(memcmp((a),(b),(n))==0)
#define RUN(fn) do { ++total; if(fn()) printf("[PASS] %s\n",#fn); else { ++failed; printf("[FAIL] %s\n",#fn); } } while(0)
void test_math(void);
void test_key_setup(void);
void test_iv_setup(void);
void test_LFSR(void);
void test_fsm(void);
void test_gen_key_stream(void);
void test_system(void);
#endif
