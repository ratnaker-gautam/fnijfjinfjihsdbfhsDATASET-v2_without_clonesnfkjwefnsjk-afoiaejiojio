//GEMINI-pro DATASET v1.0 Category: Cryptographic hash function ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define ROTL(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

// The Mysterious Puzzling Function
uint32_t perplex(uint32_t input, uint32_t key) {
    uint32_t a = input;
    uint32_t b = key;
    uint32_t c = 0x08080808;
    uint32_t d = 0x32323232;
    size_t rounds = 16;

    for (size_t i = 0; i < rounds; i++) {
        a = ROTL(a, 12) ^ (b & c) ^ (~b & d);
        b = ROTL(b, 2) ^ (a & d) ^ (~a & c);
        c = ROTL(c, 7) ^ (d & a) ^ (~d & b);
        d = ROTL(d, 5) ^ (c & b) ^ (~c & a);
    }

    return a ^ b ^ c ^ d;
}

// The Enigmatic Wrapper Function
uint32_t enigma(const char *msg, size_t len, const char *key) {
    uint32_t h = 0x42424242;
    uint32_t k = 0x01020304;

    if (!msg || len == 0 || !key)
        return h;

    for (size_t i = 0; i < strlen(key); i++)
        k = perplex(k, key[i]);

    for (size_t i = 0; i < len; i++)
        h = perplex(h, msg[i]);

    return perplex(h, k);
}

int main(void) {
    const char *msg = "The quick brown fox jumps over the lazy dog";
    const char *key = "enigma";
    uint32_t hash = enigma(msg, strlen(msg), key);

    printf("The Enigma Hash of \"%s\" with key \"%s\" is: 0x%08x\n", msg, key, hash);
    return 0;
}