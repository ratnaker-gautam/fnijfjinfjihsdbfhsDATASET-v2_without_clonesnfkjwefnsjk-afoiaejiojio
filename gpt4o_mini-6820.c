//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

typedef struct {
    unsigned long long e; // Public exponent
    unsigned long long n; // Modulus
} PublicKey;

typedef struct {
    unsigned long long d; // Private exponent
    unsigned long long n; // Modulus
} PrivateKey;

// Function to compute the GCD
unsigned long long gcd(unsigned long long a, unsigned long long b) {
    return (b == 0) ? a : gcd(b, a % b);
}

// Function to compute modular exponentiation
unsigned long long mod_exp(unsigned long long base, unsigned long long exp, unsigned long long mod) {
    unsigned long long result = 1;

    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    
    return result;
}

// Function to find modular inverse using Extended Euclidean Algorithm
unsigned long long mod_inv(unsigned long long a, unsigned long long m) {
    unsigned long long m0 = m, t, q;
    unsigned long long x0 = 0, x1 = 1;

    if (m == 1) return 0;

    while (a > 1) {
        q = a / m;
        t = m;
        m = a % m;
        a = t;
        t = x0;
        x0 = x1 - q * x0;
        x1 = t;
    }

    if (x1 < 0) x1 += m0;

    return x1;
}

// Function to generate a pair of RSA keys
void generate_keys(PublicKey* public_key, PrivateKey* private_key, unsigned long long p, unsigned long long q) {
    public_key->n = p * q;
    unsigned long long phi = (p - 1) * (q - 1);
    
    public_key->e = 65537; // A commonly used value for e

    private_key->d = mod_inv(public_key->e, phi);
    private_key->n = public_key->n;
}

// Function to encrypt a message
unsigned long long encrypt(PublicKey public_key, unsigned long long message) {
    return mod_exp(message, public_key.e, public_key.n);
}

// Function to decrypt a message
unsigned long long decrypt(PrivateKey private_key, unsigned long long cipher) {
    return mod_exp(cipher, private_key.d, private_key.n);
}

int main() {
    printf("🎉 Welcome to the Happy RSA Encryption Program! 🎉\n\n");
    
    unsigned long long p = 61;  // A prime number
    unsigned long long q = 53;  // Another prime number
    PublicKey public_key;
    PrivateKey private_key;

    // Key generation
    generate_keys(&public_key, &private_key, p, q);
    printf("Generated Public Key: (e: %llu, n: %llu)\n", public_key.e, public_key.n);
    printf("Generated Private Key: (d: %llu, n: %llu)\n\n", private_key.d, private_key.n);

    // Message to be encrypted
    unsigned long long message = 42; // The happy number!
    printf("Message to encrypt: %llu\n", message);

    // Encrypt the message
    unsigned long long cipher = encrypt(public_key, message);
    printf("Encrypted Message: %llu\n\n", cipher);

    // Decrypt the message
    unsigned long long decrypted_message = decrypt(private_key, cipher);
    printf("Decrypted Message: %llu\n", decrypted_message);

    // Check if decrypted message matches the original
    if (decrypted_message == message) {
        printf("✨ Hooray! The decryption was successful! ✨\n");
    } else {
        printf("😢 Something went wrong with the decryption!\n");
    }

    printf("❤️ Thank you for using the Happy RSA Encryption Program! ❤️\n");
    return 0;
}