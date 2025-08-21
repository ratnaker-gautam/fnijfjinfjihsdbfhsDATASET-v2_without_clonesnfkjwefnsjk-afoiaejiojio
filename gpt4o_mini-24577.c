//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function prototypes
long long gcd(long long a, long long b);
long long modInverse(long long a, long long m);
long long power(long long base, long long exp, long long mod);
void generateKeys(long long *e, long long *d, long long *n);
long long encrypt(long long plaintext, long long e, long long n);
long long decrypt(long long ciphertext, long long d, long long n);

int main() {
    long long e, d, n;
    long long plaintext, ciphertext;

    // Generate Public and Private Key
    generateKeys(&e, &d, &n);
    printf("Public Key (e: %lld, n: %lld)\n", e, n);
    printf("Private Key (d: %lld)\n", d);

    // Input plaintext
    printf("Enter a message as a number (plaintext): ");
    scanf("%lld", &plaintext);
    
    // Encrypt the plaintext
    ciphertext = encrypt(plaintext, e, n);
    printf("Encrypted message (ciphertext): %lld\n", ciphertext);

    // Decrypt the ciphertext
    plaintext = decrypt(ciphertext, d, n);
    printf("Decrypted message (plaintext): %lld\n", plaintext);

    return 0;
}

// Function to calculate gcd
long long gcd(long long a, long long b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

// Function to compute modular inverse
long long modInverse(long long a, long long m) {
    for (long long x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return -1; // If no modular inverse exists
}

// Function to perform modular exponentiation
long long power(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return result;
}

// Key generation for RSA
void generateKeys(long long *e, long long *d, long long *n) {
    long long p = 61; // First prime number
    long long q = 53; // Second prime number
    long long phi = (p - 1) * (q - 1); // φ(n)
    
    // Selecting public exponent e
    *e = 17; // commonly used value
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }

    // Calculating private key d
    *d = modInverse(*e, phi);
    
    // Calculate n
    *n = p * q;
}

// RSA encryption
long long encrypt(long long plaintext, long long e, long long n) {
    return power(plaintext, e, n);
}

// RSA decryption
long long decrypt(long long ciphertext, long long d, long long n) {
    return power(ciphertext, d, n);
}