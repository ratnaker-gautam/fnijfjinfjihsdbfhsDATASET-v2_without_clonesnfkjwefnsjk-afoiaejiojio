//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
long long gcd(long long a, long long b);
long long mod_inverse(long long a, long long m);
long long powmod(long long base, long long exp, long long mod);
void generate_keys(long long *e, long long *d, long long *n, long long p, long long q);
long long encrypt(long long plaintext, long long e, long long n);
long long decrypt(long long ciphertext, long long d, long long n);

// Function to calculate GCD
long long gcd(long long a, long long b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to find modular inverse
long long mod_inverse(long long a, long long m) {
    for (long long x = 1; x < m; x++) {
        if ((a * x) % m == 1)
            return x;
    }
    return -1; // Not found
}

// Modular exponentiation
long long powmod(long long base, long long exp, long long mod) {
    long long result = 1;
    for (long long i = 0; i < exp; i++) {
        result = (result * base) % mod;
    }
    return result;
}

// Key generation
void generate_keys(long long *e, long long *d, long long *n, long long p, long long q) {
    *n = p * q;
    long long phi = (p - 1) * (q - 1);

    // Choose e such that 1 < e < phi and gcd(e, phi) == 1
    *e = 3; // Commonly used prime
    while (gcd(*e, phi) != 1) {
        *e += 2; // Increment only odd numbers
    }

    // Calculate d
    *d = mod_inverse(*e, phi);
}

// Encryption
long long encrypt(long long plaintext, long long e, long long n) {
    return powmod(plaintext, e, n);
}

// Decryption
long long decrypt(long long ciphertext, long long d, long long n) {
    return powmod(ciphertext, d, n);
}

// Main function
int main() {
    long long p = 61; // First prime (should be larger in actual use)
    long long q = 53; // Second prime (should be larger in actual use)

    // Key variables
    long long e, d, n;

    // Key generation
    generate_keys(&e, &d, &n, p, q);
    printf("Public Key (e, n): (%lld, %lld)\n", e, n);
    printf("Private Key (d): %lld\n\n", d);

    // Example text to encrypt
    long long plaintext = 42; // Example plaintext
    printf("Plaintext: %lld\n", plaintext);
    
    // Encrypt the plaintext
    long long ciphertext = encrypt(plaintext, e, n);
    printf("Ciphertext: %lld\n", ciphertext);
    
    // Decrypt the ciphertext back to plaintext
    long long decrypted_plaintext = decrypt(ciphertext, d, n);
    printf("Decrypted Plaintext: %lld\n", decrypted_plaintext);
    
    return 0;
}