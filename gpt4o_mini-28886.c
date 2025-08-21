//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Simple structure to hold RSA key components
typedef struct {
    unsigned long e; // Public exponent
    unsigned long n; // Modulus
} RSA_PublicKey;

typedef struct {
    unsigned long d; // Private exponent
    unsigned long n; // Modulus
} RSA_PrivateKey;

// Function to calculate gcd using Euclidean algorithm
unsigned long gcd(unsigned long a, unsigned long b) {
    while (b != 0) {
        unsigned long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Function to compute modular exponentiation
unsigned long mod_exp(unsigned long base, unsigned long exp, unsigned long mod) {
    unsigned long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        exp >>= 1;
        base = (base * base) % mod;
    }
    return result;
}

// Function to find modular inverse using Extended Euclidean Algorithm
unsigned long mod_inverse(unsigned long e, unsigned long phi) {
    unsigned long m0 = phi, t, q;
    unsigned long x0 = 0, x1 = 1;

    if (phi == 1) {
        return 0;
    }

    while (e > 1) {
        q = e / phi;
        t = phi;
        phi = e % phi; e = t;
        t = x0;
        x0 = x1 - q * x0; x1 = t;
    }

    if (x1 < 0) {
        x1 += m0;
    }
    return x1;
}

// Function to generate RSA key pair
void generate_keypair(RSA_PublicKey *pubKey, RSA_PrivateKey *privKey, unsigned long p, unsigned long q) {
    pubKey->n = p * q;                  // n = p * q
    unsigned long phi = (p - 1) * (q - 1); // φ(n) = (p - 1)(q - 1)
    
    pubKey->e = 65537; // Common choice for e
    privKey->d = mod_inverse(pubKey->e, phi); // d = e^(-1) mod φ(n)
    privKey->n = pubKey->n; // n is the same for both keys
}

// Function to encrypt a message
unsigned long encrypt(unsigned long message, RSA_PublicKey pubKey) {
    return mod_exp(message, pubKey.e, pubKey.n);
}

// Function to decrypt a message
unsigned long decrypt(unsigned long ciphertext, RSA_PrivateKey privKey) {
    return mod_exp(ciphertext, privKey.d, privKey.n);
}

// Test RSA Implementation
int main() {
    RSA_PublicKey pubKey;
    RSA_PrivateKey privKey;

    unsigned long p = 61; // Example prime numbers
    unsigned long q = 53;
    
    // Generate RSA key pair
    generate_keypair(&pubKey, &privKey, p, q);

    printf("Public Key: (e: %lu, n: %lu)\n", pubKey.e, pubKey.n);
    printf("Private Key: (d: %lu, n: %lu)\n", privKey.d, privKey.n);
    
    // Example message
    unsigned long message = 42;
    printf("Original message: %lu\n", message);
    
    // Encrypt the message
    unsigned long encrypted_message = encrypt(message, pubKey);
    printf("Encrypted message: %lu\n", encrypted_message);
    
    // Decrypt the message
    unsigned long decrypted_message = decrypt(encrypted_message, privKey);
    printf("Decrypted message: %lu\n", decrypted_message);

    if (message == decrypted_message) {
        printf("Encryption and decryption work correctly!\n");
    } else {
        printf("Something went wrong with the encryption/decryption.\n");
    }

    return 0;
}