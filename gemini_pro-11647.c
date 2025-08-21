//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#ifdef Linux
#define getchar_unlocked getchar
#endif

typedef unsigned int uint;
typedef unsigned char uchar;

#define KEY 0xdeadbeef
#define EXIT 0xff

int encrypt(uchar *m, uchar *c, uint len) {
    uint i;
    uchar key = KEY;
    for (i = 0; i < len; i++) {
        c[i] = m[i] ^ key;
        key = c[i];
    }
    c[len] = EXIT;
    return len + 1;
}

int decrypt(uchar *c, uint len) {
    uint i;
    uchar key = KEY;
    for (i = 0; i < len - 1; i++) {
        c[i] = c[i] ^ key;
        key = c[i];
    }
    if (c[len - 1] == EXIT) {
        return len - 1;
    }
    return -1;
}

int main() {
    uchar buf[1024];
    uint len;
    int enc, dec;
    int i;

    printf("Enter your secret message: ");
    len = 0;
    while ((buf[len] = getchar_unlocked()) != '\n') {
        len++;
    }
    printf("\n");

    enc = encrypt(buf, buf, len);
    printf("Encrypted message: ");
    for (i = 0; i < enc; i++) {
        printf("%02x", buf[i]);
    }
    printf("\n");

    dec = decrypt(buf, enc);
    if (dec == -1) {
        printf("Error: Invalid message.\n");
        return 1;
    }
    printf("Decrypted message: %s\n", buf);

    return 0;
}