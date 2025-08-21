//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    unsigned long long int n;
    unsigned long long int e;
    unsigned long long int d;
} RSAKey;

RSAKey generateRSAKey(unsigned long long int p, unsigned long long int q) {
    RSAKey key;

    key.n = p * q;
    key.e = 65537;
    key.d = 0;

    for (unsigned long long int i = 1; i < key.n; i++) {
        if ((i * key.e) % (key.n - 1) == 1) {
            key.d = i;
            break;
        }
    }

    return key;
}

unsigned long long int encrypt(unsigned long long int m, RSAKey key) {
    return (unsigned long long int)pow(m, key.e) % key.n;
}

unsigned long long int decrypt(unsigned long long int c, RSAKey key) {
    return (unsigned long long int)pow(c, key.d) % key.n;
}

int main() {
    unsigned long long int p = 3;
    unsigned long long int q = 7;

    RSAKey key = generateRSAKey(p, q);

    unsigned long long int m = 12345;

    unsigned long long int c = encrypt(m, key);
    printf("Ciphertext: %llu\n", c);

    unsigned long long int d = decrypt(c, key);
    printf("Decrypted Text: %llu\n", d);

    return 0;
}