//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
long gcd(long a, long b);
long mod_inverse(long a, long m);
long power(long base, long exp, long mod);
void generate_keys(long *e, long *d, long *n, long p, long q);
long encrypt(long plaintext, long e, long n);
long decrypt(long ciphertext, long d, long n);

// Function to compute the Greatest Common Divisor
long gcd(long a, long b) {
    while (b != 0) {
        long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Function to find the modular inverse of a with respect to m
long mod_inverse(long a, long m) {
    for (long x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return -1; // Inverse doesn't exist
}

// Function to compute (base^exp) % mod
long power(long base, long exp, long mod) {
    long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

// Function to generate public and private keys
void generate_keys(long *e, long *d, long *n, long p, long q) {
    *n = p * q;
    long phi = (p - 1) * (q - 1);
    *e = 3; // A common choice for e

    while (gcd(*e, phi) != 1) {
        (*e)++;
    }
    
    *d = mod_inverse(*e, phi);
}

// Function to encrypt plaintext
long encrypt(long plaintext, long e, long n) {
    return power(plaintext, e, n);
}

// Function to decrypt ciphertext
long decrypt(long ciphertext, long d, long n) {
    return power(ciphertext, d, n);
}

// Main function to demonstrate RSA
int main() {
    long p = 61; // Example prime numbers
    long q = 53; // You can choose other primes
    long e, d, n;

    generate_keys(&e, &d, &n, p, q);
    
    printf("Public Key: (e: %ld, n: %ld)\n", e, n);
    printf("Private Key: (d: %ld, n: %ld)\n", d, n);

    long plaintext;
    printf("Enter plaintext (numeric value): ");
    scanf("%ld", &plaintext);

    long ciphertext = encrypt(plaintext, e, n);
    printf("Encrypted ciphertext: %ld\n", ciphertext);

    long decrypted_plaintext = decrypt(ciphertext, d, n);
    printf("Decrypted plaintext: %ld\n", decrypted_plaintext);

    return 0;
}