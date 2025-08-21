//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    unsigned long long n; // modulus
    unsigned long long e; // public exponent
    unsigned long long d; // private exponent
} RSAKey;

// Function to compute the greatest common divisor
unsigned long long gcd(unsigned long long a, unsigned long long b) {
    return b == 0 ? a : gcd(b, a % b);
}

// Function to compute the modular exponentiation
unsigned long long mod_exp(unsigned long long base, unsigned long long exp, unsigned long long mod) {
    unsigned long long result = 1;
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

// Function to generate RSA key pair
RSAKey generate_keypair(int bits) {
    unsigned long long p = 61; // for simplicity, use small prime numbers
    unsigned long long q = 53;
    unsigned long long n = p * q;
    unsigned long long phi = (p - 1) * (q - 1);

    unsigned long long e = 3;
    while (gcd(e, phi) != 1) {
        e++;
    }

    unsigned long long d = 0;
    for (unsigned long long i = 1; i < phi; ++i) {
        if ((e * i) % phi == 1) {
            d = i;
            break;
        }
    }

    RSAKey key;
    key.n = n;
    key.e = e;
    key.d = d;
    return key;
}

// Function to encrypt message using public key
unsigned long long encrypt(unsigned long long msg, RSAKey pubkey) {
    return mod_exp(msg, pubkey.e, pubkey.n);
}

// Function to decrypt message using private key
unsigned long long decrypt(unsigned long long encrypted_msg, RSAKey privkey) {
    return mod_exp(encrypted_msg, privkey.d, privkey.n);
}

// Function to simulate decentralized nodes communicating
void decentralized_communication() {
    RSAKey key_pair = generate_keypair(16);

    unsigned long long message = 123; // Example message
    printf("Original Message: %llu\n", message);

    // Encrypt
    unsigned long long encrypted_msg = encrypt(message, key_pair);
    printf("Encrypted Message: %llu\n", encrypted_msg);

    // Decrypt
    unsigned long long decrypted_msg = decrypt(encrypted_msg, key_pair);
    printf("Decrypted Message: %llu\n", decrypted_msg);

    if (decrypted_msg == message) {
        printf("Decryption successful: the original and decrypted messages match!\n");
    } else {
        printf("Decryption failed: the original and decrypted messages do not match.\n");
    }
}

int main() {
    decentralized_communication();
    return 0;
}