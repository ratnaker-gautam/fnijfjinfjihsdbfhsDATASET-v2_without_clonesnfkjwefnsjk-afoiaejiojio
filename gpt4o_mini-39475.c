//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

// Function to compute the gcd of two numbers
long long gcd(long long a, long long b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

// Function to perform modular exponentiation
long long mod_exp(long long base, long long exp, long long mod) {
    long long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        exp = exp >> 1; // Divide exp by 2
        base = (base * base) % mod;
    }
    return result;
}

// Function to generate random prime numbers (simple version)
long long generate_prime() {
    return (rand() % 100) + 20; // Generate a num from 20 to 119
}

// Function to calculate modular inverse
long long mod_inverse(long long e, long long phi) {
    for (long long x = 1; x < phi; x++) {
        if ((e * x) % phi == 1) {
            return x;
        }
    }
    return -1; // Inverse not found
}

// Struct to hold RSA keys
typedef struct {
    long long public_key;
    long long private_key;
    long long n;
} RSAKeys;

// Function to generate RSA keys
RSAKeys generate_keys() {
    long long p = generate_prime();
    long long q = generate_prime();
    
    long long n = p * q;
    long long phi = (p - 1) * (q - 1);
    
    long long e = 3; // Choose a small value for e
    while (gcd(e, phi) != 1) {
        e++;
    }
    
    long long d = mod_inverse(e, phi);
    
    RSAKeys keys = {e, d, n};
    return keys;
}

// Function to encrypt a message using RSA
long long encrypt(long long message, long long public_key, long long n) {
    return mod_exp(message, public_key, n);
}

// Function to decrypt a message using RSA
long long decrypt(long long cipher_text, long long private_key, long long n) {
    return mod_exp(cipher_text, private_key, n);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    
    // Generate keys for User 1
    RSAKeys user1_keys = generate_keys();
    printf("User 1 Public Key: %lld, Private Key: %lld, n: %lld\n", 
           user1_keys.public_key, user1_keys.private_key, user1_keys.n);
    
    // Generate keys for User 2
    RSAKeys user2_keys = generate_keys();
    printf("User 2 Public Key: %lld, Private Key: %lld, n: %lld\n", 
           user2_keys.public_key, user2_keys.private_key, user2_keys.n);
    
    // Message to be sent
    long long message = 42;
    printf("Original Message: %lld\n", message);
    
    // User 1 encrypts the message for User 2 using User 2's public key
    long long cipher_text = encrypt(message, user2_keys.public_key, user2_keys.n);
    printf("Cipher Text: %lld\n", cipher_text);
    
    // User 2 decrypts the message
    long long decrypted_message = decrypt(cipher_text, user2_keys.private_key, user2_keys.n);
    printf("Decrypted Message: %lld\n", decrypted_message);
    
    return 0;
}