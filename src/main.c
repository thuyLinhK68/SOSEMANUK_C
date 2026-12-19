#include "sosemanuk.h"
#include <stdio.h>
#include <string.h>

static void hex_print(const uint8_t *data,size_t n) {
    for (size_t i=0;i<n;++i) printf("%02X", (unsigned)data[i]);
    putchar('\n');
}
int main(void) {
    const uint8_t key[]={0xA7,0xC0,0x83,0xFE,0xB7};
    const uint8_t iv[]={0x00,0x11,0x22,0x33,0x44,0x55,0x66,0x77,
                        0x88,0x99,0xAA,0xBB,0xCC,0xDD,0xEE,0xFF};
    uint8_t stream[32],encrypted[sizeof "SOSEMANUK HUST"-1],
            decrypted[sizeof "SOSEMANUK HUST"];
    const uint8_t message[]="SOSEMANUK HUST";
    sosemanuk_ctx ctx;
    if (sosemanuk_init(&ctx,key,sizeof key,iv,sizeof iv) ||
        sosemanuk_generate(&ctx,stream,sizeof stream)) return 1;
    printf("Key: "); hex_print(key,sizeof key);
    printf("IV : "); hex_print(iv,sizeof iv);
    printf("Keystream (32 bytes): "); hex_print(stream,sizeof stream);
    /* Demo only: reinitialize for encryption and decryption of one message. */
    if (sosemanuk_init(&ctx,key,sizeof key,iv,sizeof iv) ||
        sosemanuk_xor(&ctx,message,encrypted,sizeof encrypted) ||
        sosemanuk_init(&ctx,key,sizeof key,iv,sizeof iv) ||
        sosemanuk_xor(&ctx,encrypted,decrypted,sizeof encrypted)) return 1;
    decrypted[sizeof encrypted]=0;
    printf("Plaintext : %s\n",(const char*)message);
    printf("Ciphertext: "); hex_print(encrypted,sizeof encrypted);
    printf("Decrypted : %s\n",(char*)decrypted);
    return memcmp(message,decrypted,sizeof message)!=0;
}
