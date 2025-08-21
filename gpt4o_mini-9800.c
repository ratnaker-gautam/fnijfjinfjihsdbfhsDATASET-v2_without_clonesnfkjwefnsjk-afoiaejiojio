//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function prototypes
long long gcd(long long a, long long b);
long long modInverse(long long a, long long m);
long long power(long long base, long long exp, long long mod);
void generateKeys(long long *e, long long *d, long long *n, long long p, long long q);
long long encrypt(long long plaintext, long long e, long long n);
long long decrypt(long long ciphertext, long long d, long long n);

int main() {
    long long p = 61; // First prime number
    long long q = 53; // Second prime number
    long long n, e, d;
    
    // Key Generation
    generateKeys(&e, &d, &n, p, q);
    
    printf("Public Key (e, n): (%lld, %lld)\n", e, n);
    printf("Private Key (d): %lld\n", d);

    // Encrypting a message
    long long plaintext;
    printf("Enter message to encrypt (as a number): ");
    scanf("%lld", &plaintext);
    
    long long ciphertext = encrypt(plaintext, e, n);
    printf("Encrypted message: %lld\n", ciphertext);
    
    // Decrypting the message
    long long decryptedtext = decrypt(ciphertext, d, n);
    printf("Decrypted message: %lld\n", decryptedtext);

    return 0;
}

// Function to compute gcd
long long gcd(long long a, long long b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

// Function to compute modular inverse
long long modInverse(long long a, long long m) {
    a = a % m;
    for (long long x = 1; x < m; x++) {
        if ((a * x) % m == 1) return x;
    }
    return -1; // Modular inverse doesn't exist
}

// Function to perform modular exponentiation
long long power(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;
    
    while (exp > 0) {
        if (exp % 2 == 1) 
            result = (result * base) % mod;
        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return result;
}

// Key generation function
void generateKeys(long long *e, long long *d, long long *n, long long p, long long q) {
    *n = p * q;                // Calculate n
    long long phi = (p - 1) * (q - 1); // Calculate φ(n)

    // Choosing e
    *e = 3; // We can choose 3 as a small prime
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }

    // Calculate d
    *d = modInverse(*e, phi);
}

// Function to encrypt a message
long long encrypt(long long plaintext, long long e, long long n) {
    return power(plaintext, e, n);
}

// Function to decrypt a message
long long decrypt(long long ciphertext, long long d, long long n) {
    return power(ciphertext, d, n);
}