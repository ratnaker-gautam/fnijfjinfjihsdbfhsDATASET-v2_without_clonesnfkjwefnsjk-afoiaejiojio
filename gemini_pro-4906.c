//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int p;
    int q;
    int n;
    int e;
    int d;
} RSAKey;

RSAKey generate_key(int p, int q) {
    RSAKey key;
    key.p = p;
    key.q = q;
    key.n = p * q;
    key.e = 3;
    while (gcd(key.e, (p - 1) * (q - 1)) != 1)
        key.e += 2;
    key.d = mod_inverse(key.e, (p - 1) * (q - 1));
    return key;
}

int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

int mod_inverse(int a, int m) {
    int x, y, gcd;
    extended_gcd(a, m, &x, &y, &gcd);
    if (gcd != 1)
        return -1;
    return (x % m + m) % m;
}

void extended_gcd(int a, int b, int *x, int *y, int *gcd) {
    if (b == 0) {
        *x = 1;
        *y = 0;
        *gcd = a;
        return;
    }
    extended_gcd(b, a % b, x, y, gcd);
    int temp = *x;
    *x = *y;
    *y = temp - (a / b) * *y;
}

int encrypt(int m, RSAKey key) {
    return mod_pow(m, key.e, key.n);
}

int decrypt(int c, RSAKey key) {
    return mod_pow(c, key.d, key.n);
}

int mod_pow(int base, int exponent, int modulus) {
    if (exponent == 0)
        return 1;
    if (exponent == 1)
        return base;
    int temp = mod_pow(base, exponent / 2, modulus);
    temp = (temp * temp) % modulus;
    if (exponent % 2 == 1)
        return (temp * base) % modulus;
    return temp;
}

int main() {
    RSAKey key = generate_key(11, 13);
    int plaintext = 10;
    int ciphertext = encrypt(plaintext, key);
    int decryptedtext = decrypt(ciphertext, key);
    printf("Plaintext: %d\nCiphertext: %d\nDecryptedtext: %d\n", plaintext, ciphertext, decryptedtext);
    return 0;
}