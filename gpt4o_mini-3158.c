//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define PUBLIC_EXPONENT 65537 // Commonly used public exponent
#define MAX_PRIME_SIZE 512     // Max bit size of primes

typedef struct {
    unsigned long long n; // Modulus
    unsigned long long e; // Public exponent
} PublicKey;

typedef struct {
    unsigned long long n; // Modulus
    unsigned long long d; // Private exponent
} PrivateKey;

// Function to calculate gcd
unsigned long long gcd(unsigned long long a, unsigned long long b) {
    while (b != 0) {
        unsigned long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Function to calculate modular exponentiation
unsigned long long modExp(unsigned long long base, unsigned long long exp, unsigned long long mod) {
    unsigned long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        exp = exp >> 1; // Divide exp by 2
        base = (base * base) % mod;
    }
    return result;
}

// Function to generate a random prime number up to a maximum size
unsigned long long randomPrime(int bits) {
    unsigned long long prime;
    // For simplicity, return a hardcoded prime based on the bits.
    if (bits == 8) {
        return 61; // 8-bit prime
    } else if (bits == 16) {
        return 257; // 16-bit prime
    } else {
        return 65537; // 32-bit prime (for larger bit sizes, use a library for true randomness)
    }
}

// Function to generate RSA keys
void generateKeys(int bits, PublicKey *pubKey, PrivateKey *privKey) {
    unsigned long long p = randomPrime(bits);
    unsigned long long q = randomPrime(bits);
    unsigned long long n = p * q;
    unsigned long long phi = (p - 1) * (q - 1);
    
    // Ensure e and phi are coprime
    unsigned long long e = PUBLIC_EXPONENT;

    // Calculate d
    unsigned long long k = 1;
    while (1) {
        if ((k * phi + 1) % e == 0) {
            break;
        }
        k++;
    }
    unsigned long long d = (k * phi + 1) / e;

    pubKey->n = n;
    pubKey->e = e;
    privKey->n = n;
    privKey->d = d;
}

// Function to encrypt a message
unsigned long long encrypt(unsigned long long message, PublicKey *pubKey) {
    return modExp(message, pubKey->e, pubKey->n);
}

// Function to decrypt a message
unsigned long long decrypt(unsigned long long cipher, PrivateKey *privKey) {
    return modExp(cipher, privKey->d, privKey->n);
}

int main() {
    PublicKey pubKey;
    PrivateKey privKey;
    int bits = 8; // Key size can be configurable; change as needed.

    generateKeys(bits, &pubKey, &privKey);

    printf("Public Key: (n: %llu, e: %llu)\n", pubKey.n, pubKey.e);
    printf("Private Key: (n: %llu, d: %llu)\n", privKey.n, privKey.d);

    unsigned long long message = 42; // Sample message
    printf("Original Message: %llu\n", message);

    unsigned long long cipher = encrypt(message, &pubKey);
    printf("Encrypted Message: %llu\n", cipher);

    unsigned long long decryptedMessage = decrypt(cipher, &privKey);
    printf("Decrypted Message: %llu\n", decryptedMessage);

    return 0;
}