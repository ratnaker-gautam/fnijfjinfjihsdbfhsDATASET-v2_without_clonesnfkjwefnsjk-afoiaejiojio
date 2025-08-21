//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Euclidean Algorithm to find GCD
int gcd(int a, int b) {
    while (b) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Modular Exponentiation
int modpow(int base, int exponent, int modulus) {
    int result = 1;
    while (exponent > 0) {
        if (exponent % 2 == 1) {
            result = (result * base) % modulus;
        }
        base = (base * base) % modulus;
        exponent /= 2;
    }
    return result;
}

// Fermat's Little Theorem to find the inverse modulo
int modinv(int a, int m) {
    return modpow(a, m - 2, m);
}

// Key Generation
void keygen(int p, int q, int *e, int *d, int *n) {
    // Calculate n
    *n = p * q;
    
    // Calculate Euler Totient of n
    int phi_n = (p - 1) * (q - 1);

    // Select e such that 1 < e < phi_n and gcd(e, phi_n) = 1
    int i;
    do {
        *e = rand() % phi_n + 1;
        i = gcd(*e, phi_n);
    } while (i != 1);

    // Calculate d such that d ≡ e^-1 (mod phi_n)
    *d = modinv(*e, phi_n);
}

// Encryption
int encrypt(int plaintext, int e, int n) {
    return modpow(plaintext, e, n);
}

// Decryption
int decrypt(int ciphertext, int d, int n) {
    return modpow(ciphertext, d, n);
}

int main() {
    // Prime numbers p and q
    int p = 17;
    int q = 11;

    // Public and private keys
    int e, d, n;

    // Generate key pair
    keygen(p, q, &e, &d, &n);

    printf("Public Key (e, n): (%d, %d)\n", e, n);
    printf("Private Key (d, n): (%d, %d)\n", d, n);

    // Plaintext
    int plaintext = 123;

    // Encryption
    int ciphertext = encrypt(plaintext, e, n);

    printf("Ciphertext: %d\n", ciphertext);

    // Decryption
    int decryptedtext = decrypt(ciphertext, d, n);

    printf("Decrypted Text: %d\n", decryptedtext);

    return 0;
}