//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    unsigned long long n; // modulus
    unsigned long long e; // public exponent
} PublicKey;

typedef struct {
    unsigned long long n; // modulus
    unsigned long long d; // private exponent
} PrivateKey;

unsigned long long gcd(unsigned long long a, unsigned long long b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

unsigned long long extended_gcd(unsigned long long a, unsigned long long b, unsigned long long* x, unsigned long long* y) {
    if (a == 0) {
        *x = 0;
        *y = 1;
        return b;
    }
    unsigned long long x1, y1; // To store results of recursive call
    unsigned long long gcd = extended_gcd(b % a, a, &x1, &y1);
    *x = y1 - (b / a) * x1;
    *y = x1;
    return gcd;
}

unsigned long long mod_inverse(unsigned long long a, unsigned long long m) {
    unsigned long long x, y;
    unsigned long long g = extended_gcd(a, m, &x, &y);
    if (g != 1) {
        fprintf(stderr, "Inverse doesn't exist\n");
        exit(EXIT_FAILURE);
    } else {
        return (x % m + m) % m; // Ensure x is positive
    }
}

unsigned long long mod_exp(unsigned long long base, unsigned long long exp, unsigned long long mod) {
    if (exp == 0)
        return 1;
    unsigned long long half = mod_exp(base, exp / 2, mod);
    if (exp % 2 == 0)
        return (half * half) % mod;
    else
        return (base * half * half) % mod;
}

void generate_keypair(unsigned long long p, unsigned long long q, PublicKey* pubKey, PrivateKey* privKey) {
    unsigned long long n = p * q;
    unsigned long long phi = (p - 1) * (q - 1);

    unsigned long long e = 3; // Choose a small prime
    while (gcd(e, phi) != 1) {
        e++;
    }

    pubKey->n = n;
    pubKey->e = e;

    privKey->n = n;
    privKey->d = mod_inverse(e, phi);
}

unsigned long long encrypt(PublicKey pubKey, unsigned long long plaintext) {
    return mod_exp(plaintext, pubKey.e, pubKey.n);
}

unsigned long long decrypt(PrivateKey privKey, unsigned long long ciphertext) {
    return mod_exp(ciphertext, privKey.d, privKey.n);
}

int main() {
    unsigned long long p = 61; // First prime
    unsigned long long q = 53; // Second prime

    PublicKey pubKey;
    PrivateKey privKey;

    generate_keypair(p, q, &pubKey, &privKey);

    printf("Public Key: (n: %llu, e: %llu)\n", pubKey.n, pubKey.e);
    printf("Private Key: (n: %llu, d: %llu)\n", privKey.n, privKey.d);

    unsigned long long plaintext = 12345;
    printf("Plaintext: %llu\n", plaintext);

    unsigned long long ciphertext = encrypt(pubKey, plaintext);
    printf("Ciphertext: %llu\n", ciphertext);

    unsigned long long decryptedtext = decrypt(privKey, ciphertext);
    printf("Decrypted Text: %llu\n", decryptedtext);

    return 0;
}