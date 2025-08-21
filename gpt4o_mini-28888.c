//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define PUBLIC_EXPONENT 65537
#define BUFFER_SIZE 256

typedef struct {
    uint64_t n; // modulus
    uint64_t e; // public exponent
} PublicKey;

typedef struct {
    uint64_t n; // modulus
    uint64_t d; // private exponent
} PrivateKey;

// Function to perform modular exponentiation
uint64_t mod_exp(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2) {
            result = (result * base) % mod;
        }
        exp = exp >> 1; // divide by 2
        base = (base * base) % mod;
    }
    return result;
}

// Function to generate keys (simplified, for real usage - more complexity needed)
void generate_keys(PublicKey *pub, PrivateKey *priv, uint64_t p, uint64_t q) {
    pub->n = p * q; // modulus
    uint64_t phi = (p - 1) * (q - 1); // Euler's totient
    pub->e = PUBLIC_EXPONENT;

    // Compute the private exponent d using the Extended Euclidean Algorithm
    uint64_t k = 1; // we will work on the equation e * d = 1 (mod phi)
    while ((k * phi + 1) % pub->e != 0) {
        k++;
    }
    priv->d = (k * phi + 1) / pub->e; // calculate d
    priv->n = pub->n; // keep n the same for private key
}

// Function to encrypt a message using the public key
uint64_t encrypt(PublicKey *pub, uint64_t message) {
    return mod_exp(message, pub->e, pub->n);
}

// Function to decrypt a message using the private key
uint64_t decrypt(PrivateKey *priv, uint64_t cipher) {
    return mod_exp(cipher, priv->d, priv->n);
}

// Main function
int main() {
    PublicKey pub;
    PrivateKey priv;

    // Using small prime numbers for demonstration
    uint64_t p = 61; // prime
    uint64_t q = 53; // prime

    generate_keys(&pub, &priv, p, q);

    printf("Public Key: (n: %llu, e: %llu)\n", pub.n, pub.e);
    printf("Private Key: (n: %llu, d: %llu)\n", priv.n, priv.d);

    uint64_t message;
    printf("Enter a message (numeric value < n): ");
    scanf("%llu", &message);

    if (message >= pub.n) {
        printf("Message must be less than n: %llu\n", pub.n);
        return 1;
    }

    uint64_t cipher = encrypt(&pub, message);
    printf("Encrypted message: %llu\n", cipher);

    uint64_t decrypted = decrypt(&priv, cipher);
    printf("Decrypted message: %llu\n", decrypted);

    return 0;
}