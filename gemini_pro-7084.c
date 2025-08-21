//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Key generation function
int generate_keys(int p, int q, int *n, int *e, int *d) {
    *n = p * q;
    int phi_n = (p - 1) * (q - 1);

    // Find a prime number e such that gcd(e, phi_n) = 1
    for (*e = 2; *e < phi_n; (*e)++) {
        if (gcd(*e, phi_n) == 1) {
            break;
        }
    }

    // Find the multiplicative inverse of e modulo phi_n
    *d = multiplicative_inverse(*e, phi_n);

    return 0;
}

// Greatest common divisor function
int gcd(int a, int b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

// Multiplicative inverse function
int multiplicative_inverse(int a, int b) {
    int x, y, gcd;
    extended_gcd(a, b, &x, &y, &gcd);

    if (gcd != 1) {
        return -1;  // No multiplicative inverse exists
    }

    return (x % b + b) % b;
}

// Extended greatest common divisor function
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

// Encryption function
int encrypt(int plaintext, int e, int n) {
    return (int)pow(plaintext, e) % n;
}

// Decryption function
int decrypt(int ciphertext, int d, int n) {
    return (int)pow(ciphertext, d) % n;
}

int main() {
    // Prime numbers p and q
    int p = 11;
    int q = 13;

    // Public key (n, e)
    int n, e;

    // Private key (d)
    int d;

    // Generate public and private keys
    generate_keys(p, q, &n, &e, &d);

    // Sample plaintext message
    int plaintext = 123;

    // Encrypt the plaintext using the public key
    int ciphertext = encrypt(plaintext, e, n);

    // Decrypt the ciphertext using the private key
    int decrypted_plaintext = decrypt(ciphertext, d, n);

    // Print the plaintext, ciphertext, and decrypted plaintext
    printf("Plaintext: %d\n", plaintext);
    printf("Ciphertext: %d\n", ciphertext);
    printf("Decrypted plaintext: %d\n", decrypted_plaintext);

    return 0;
}