//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int p;
    int q;
    int n;
    int e;
    int d;
} RSA_KEY;

void generate_rsa_keys(RSA_KEY *key) {
    key->p = 3;
    key->q = 11;
    key->n = key->p * key->q;
    key->e = 3;
    key->d = 1;
    while ((key->d * key->e) % (key->p - 1) * (key->q - 1) != 1) {
        key->d++;
    }
}

void print_rsa_keys(RSA_KEY *key) {
    printf("p: %d\n", key->p);
    printf("q: %d\n", key->q);
    printf("n: %d\n", key->n);
    printf("e: %d\n", key->e);
    printf("d: %d\n", key->d);
}

int encrypt(RSA_KEY *key, int m) {
    return (int) pow(m, key->e) % key->n;
}

int decrypt(RSA_KEY *key, int c) {
    return (int) pow(c, key->d) % key->n;
}

int main() {
    RSA_KEY key;
    generate_rsa_keys(&key);
    print_rsa_keys(&key);
    int m = 123;
    int c = encrypt(&key, m);
    printf("Encrypted: %d\n", c);
    int dec = decrypt(&key, c);
    printf("Decrypted: %d\n", dec);
    return 0;
}