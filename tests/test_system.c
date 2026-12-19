#include "test.h"
#include "vectors.h"
static int init(sosemanuk_ctx *ctx) { return sosemanuk_init(ctx,ref_key,sizeof ref_key,ref_iv,sizeof ref_iv); }
static int reference_first_block(void) {
    sosemanuk_ctx c; uint8_t out[16]; EQ(init(&c),0); EQ(sosemanuk_generate(&c,out,sizeof out),0);
    SAME(out,reference,sizeof out); return 1;
}
static int reference_all_160(void) {
    sosemanuk_ctx c; uint8_t out[160]; EQ(init(&c),0); EQ(sosemanuk_generate(&c,out,sizeof out),0);
    SAME(out,reference,sizeof out); return 1;
}
static int length_and_prefix(void) {
    const size_t lens[]={0,1,3,4,15,16,17,31,32,33,159,160};
    for(size_t i=0;i<sizeof lens/sizeof lens[0];++i) {
        sosemanuk_ctx c; uint8_t out[160]; EQ(init(&c),0);
        EQ(sosemanuk_generate(&c,out,lens[i]),0); SAME(out,reference,lens[i]);
    } return 1;
}
static int chunked_stream(void) {
    sosemanuk_ctx c; uint8_t out[160]; EQ(init(&c),0); size_t pos=0;
    const size_t chunks[]={1,15,17,2,65,60};
    for(size_t i=0;i<6;++i) { EQ(sosemanuk_generate(&c,out+pos,chunks[i]),0); pos+=chunks[i]; }
    EQ(pos,160); SAME(out,reference,sizeof out); return 1;
}
static int sensitivity(void) {
    uint8_t k[sizeof ref_key],iv[sizeof ref_iv],out[64]; sosemanuk_ctx c;
    memcpy(k,ref_key,sizeof k); memcpy(iv,ref_iv,sizeof iv); k[0]^=1;
    EQ(sosemanuk_init(&c,k,sizeof k,iv,sizeof iv),0); EQ(sosemanuk_generate(&c,out,64),0); CHECK(memcmp(out,reference,64)!=0);
    iv[0]^=1; EQ(sosemanuk_init(&c,ref_key,sizeof ref_key,iv,sizeof iv),0);
    EQ(sosemanuk_generate(&c,out,64),0); CHECK(memcmp(out,reference,64)!=0); return 1;
}
static int zero_plaintext(void) {
    uint8_t p[160]={0},out[160]; sosemanuk_ctx c; EQ(init(&c),0);
    EQ(sosemanuk_xor(&c,p,out,sizeof out),0); SAME(out,reference,sizeof out); return 1;
}
static int encrypt_decrypt(void) {
    uint8_t p[256],cipher[256],decoded[256]; sosemanuk_ctx a,b;
    for(unsigned i=0;i<256;++i)p[i]=(uint8_t)i;
    EQ(init(&a),0); EQ(init(&b),0); EQ(sosemanuk_xor(&a,p,cipher,256),0);
    EQ(sosemanuk_xor(&b,cipher,decoded,256),0); SAME(decoded,p,256); return 1;
}
static int in_place_and_chunked_xor(void) {
    uint8_t p[97],out[97]; sosemanuk_ctx a,b;
    for(unsigned i=0;i<97;++i)p[i]=out[i]=(uint8_t)(i*3);
    EQ(init(&a),0); EQ(sosemanuk_xor(&a,out,out,7),0); EQ(sosemanuk_xor(&a,out+7,out+7,90),0);
    EQ(init(&b),0); EQ(sosemanuk_xor(&b,out,out,97),0); SAME(out,p,sizeof out); return 1;
}
static int invalid_inputs(void) {
    uint8_t key[33]={0},iv[17]={0}; sosemanuk_ctx c;
    EQ(sosemanuk_init(&c,key,0,iv,16),-1); EQ(sosemanuk_init(&c,key,33,iv,16),-1);
    EQ(sosemanuk_init(&c,key,16,iv,15),-1); EQ(sosemanuk_init(&c,key,16,iv,17),-1);
    EQ(init(&c),0); EQ(sosemanuk_generate(&c,NULL,1),-1); EQ(sosemanuk_generate(&c,NULL,0),0);
    EQ(sosemanuk_xor(&c,NULL,NULL,0),0); EQ(sosemanuk_xor(&c,NULL,NULL,1),-1); return 1;
}
static int group_regression(void) {
    const uint8_t iv[]={0x88,0x99,0xaa,0xbb,0xcc,0xdd,0xee,0xff,0,0x11,0x22,0x33,0x44,0x55,0x66,0x77};
    uint8_t out[64]; sosemanuk_ctx c;
    EQ(sosemanuk_init(&c,ref_iv,16,iv,16),0); EQ(sosemanuk_generate(&c,out,64),0);
    SAME(out,group_expected,64); return 1;
}
static int estream_digest(void) {
    uint8_t digest[64]={0},out[64]; sosemanuk_ctx c;
    EQ(sosemanuk_init(&c,digest_key,sizeof digest_key,digest_iv,sizeof digest_iv),0);
    for(unsigned block=0;block<2048;++block) {
        EQ(sosemanuk_generate(&c,out,64),0); for(unsigned i=0;i<64;++i)digest[i]^=out[i];
    } SAME(digest,digest_expected,64); return 1;
}
static int independent_contexts(void) {
    sosemanuk_ctx a,b; uint8_t x[160],y[160]; EQ(init(&a),0); EQ(init(&b),0);
    EQ(sosemanuk_generate(&a,x,17),0); EQ(sosemanuk_generate(&b,y,160),0);
    EQ(sosemanuk_generate(&a,x+17,143),0); SAME(x,y,160); SAME(x,reference,160); return 1;
}
static int mixed_generate_xor(void) {
    sosemanuk_ctx c; uint8_t first[7],plain[153]={0},out[153];
    EQ(init(&c),0); EQ(sosemanuk_generate(&c,first,7),0);
    EQ(sosemanuk_xor(&c,plain,out,sizeof out),0);
    SAME(first,reference,7); SAME(out,reference+7,sizeof out); return 1;
}
void test_system(void) { RUN(reference_first_block); RUN(reference_all_160); RUN(length_and_prefix); RUN(chunked_stream); RUN(sensitivity); RUN(zero_plaintext); RUN(encrypt_decrypt); RUN(in_place_and_chunked_xor); RUN(invalid_inputs); RUN(group_regression); RUN(estream_digest); RUN(independent_contexts); RUN(mixed_generate_xor); }
