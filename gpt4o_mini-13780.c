//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    long long n;  // Modulus
    long long e;  // Public exponent
    long long d;  // Private exponent
} RSAKey;

// Function to compute gcd of two numbers
long long gcd(long long a, long long b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

// Function for Modular Exponentiation
long long mod_exp(long long base, long long exp, long long mod) {
    long long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) {  // If exp is odd, multiply base with result
            result = (result * base) % mod;
        }
        base = (base * base) % mod; // Square the base
        exp /= 2;
    }
    return result;
}

// Function to calculate modular multiplicative inverse
long long mod_inverse(long long a, long long m) {
    for (long long x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return -1; // Inverse doesn't exist
}

// Function to generate RSA keys
RSAKey generate_RSA_keys(long long p, long long q) {
    RSAKey key;
    key.n = p * q;
    long long phi = (p - 1) * (q - 1);
    
    // Choosing e
    do {
        key.e = rand() % (phi - 2) + 2;  // e in range [2, phi-1]
    } while (gcd(key.e, phi) != 1); // e must be coprime with phi

    // Calculate d
    key.d = mod_inverse(key.e, phi);
    
    return key;
}

// Function to encrypt plaintext
long long encrypt(long long plaintext, RSAKey key) {
    return mod_exp(plaintext, key.e, key.n);
}

// Function to decrypt ciphertext
long long decrypt(long long ciphertext, RSAKey key) {
    return mod_exp(ciphertext, key.d, key.n);
}

// Function to get a prime number using trial division (Very basic implementation)
int is_prime(long long num) {
    if (num <= 1) return 0;
    if (num <= 3) return 1;
    if (num % 2 == 0 || num % 3 == 0) return 0;
    for (long long i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return 0;
    }
    return 1;
}

// Main function
int main() {
    long long p, q;
    
    // Generate two distinct prime numbers
    do {
        p = rand() % 100 + 50; // Random prime candidate
    } while (!is_prime(p));
    
    do {
        q = rand() % 100 + 50; // Random prime candidate
    } while (!is_prime(q) || p == q);

    printf("Generated primes: p = %lld, q = %lld\n", p, q);
    
    // Generate RSA keys
    RSAKey key = generate_RSA_keys(p, q);
    
    printf("Public Key (n, e): (%lld, %lld)\n", key.n, key.e);
    printf("Private Key (n, d): (%lld, %lld)\n", key.n, key.d);

    long long plaintext;
    printf("Enter plaintext number to encrypt (0 - %lld): ", key.n - 1);
    scanf("%lld", &plaintext);
    
    if (plaintext < 0 || plaintext >= key.n) {
        printf("Invalid plaintext. Must be in the range [0, %lld].\n", key.n - 1);
        return 1;
    }

    long long ciphertext = encrypt(plaintext, key);
    printf("Encrypted ciphertext: %lld\n", ciphertext);
    
    long long decryptedtext = decrypt(ciphertext, key);
    printf("Decrypted text: %lld\n", decryptedtext);

    return 0;
}