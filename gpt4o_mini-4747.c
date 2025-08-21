//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct {
    unsigned long e; // Public exponent
    unsigned long d; // Private exponent
    unsigned long n; // Modulus
} RSAKey;

unsigned long gcd(unsigned long a, unsigned long b) {
    while (b != 0) {
        unsigned long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

unsigned long mod_inverse(unsigned long a, unsigned long m) {
    a = a % m;
    for (unsigned long x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return 0; // Should never happen if inputs are correct
}

unsigned long power_mod(unsigned long base, unsigned long exponent, unsigned long modulus) {
    unsigned long result = 1;
    base = base % modulus;
    while (exponent > 0) {
        if (exponent % 2 == 1) {
            result = (result * base) % modulus;
        }
        exponent = exponent >> 1; // Divide exponent by 2
        base = (base * base) % modulus;
    }
    return result;
}

RSAKey generate_keypair(unsigned long p, unsigned long q) {
    RSAKey key;
    unsigned long phi = (p - 1) * (q - 1);
    
    key.n = p * q;

    // Choosing e such that 1 < e < phi and gcd(e, phi) = 1
    key.e = 3; // Start with small prime
    while (gcd(key.e, phi) != 1) {
        key.e += 2; // Skip even numbers
    }

    // Calculate d
    key.d = mod_inverse(key.e, phi);
    
    return key;
}

unsigned long encrypt(unsigned long plaintext, RSAKey publicKey) {
    return power_mod(plaintext, publicKey.e, publicKey.n);
}

unsigned long decrypt(unsigned long ciphertext, RSAKey privateKey) {
    return power_mod(ciphertext, privateKey.d, privateKey.n);
}

int main() {
    // Choosing two prime numbers for RSA key generation
    unsigned long p = 61;
    unsigned long q = 53;

    // Generate RSA key pair
    RSAKey key = generate_keypair(p, q);

    printf("Public Key: (e: %lu, n: %lu)\n", key.e, key.n);
    printf("Private Key: (d: %lu, n: %lu)\n", key.d, key.n);

    // Example of encrypting and decrypting a message
    unsigned long plaintext = 65; // Example message
    unsigned long ciphertext = encrypt(plaintext, key);
    printf("Encrypted message: %lu\n", ciphertext);

    unsigned long decrypted_message = decrypt(ciphertext, key);
    printf("Decrypted message: %lu\n", decrypted_message);

    return 0;
}