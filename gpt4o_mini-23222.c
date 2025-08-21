//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

// Function prototypes.
long long gcd(long long a, long long b);
long long modInverse(long long a, long long m);
long long power(long long base, long long exp, long long mod);
void generateKeys(long long *publicKey, long long *privateKey, long long *n);
long long encrypt(long long plainText, long long publicKey, long long n);
long long decrypt(long long cipherText, long long privateKey, long long n);

int main() {
    srand(time(NULL)); // Seed random number generator
    long long p = 61; // First prime (feel free to use larger primes)
    long long q = 53; // Second prime
    long long publicKey, privateKey, n;

    printf("=== RSA Public-Key Algorithm Implementation ===\n");

    // Generate keys
    generateKeys(&publicKey, &privateKey, &n);

    printf("Public Key: (e: %lld, n: %lld)\n", publicKey, n);
    printf("Private Key: d: %lld\n", privateKey);

    // Example plaintext
    long long plainText = 42; // Example plaintext
    printf("Plaintext: %lld\n", plainText);
    
    // Encrypt the plaintext
    long long cipherText = encrypt(plainText, publicKey, n);
    printf("Ciphertext: %lld\n", cipherText);

    // Decrypt the ciphertext
    long long decryptedText = decrypt(cipherText, privateKey, n);
    printf("Decrypted Text: %lld\n", decryptedText);

    return 0;
}

// Function to find greatest common divisor
long long gcd(long long a, long long b) {
    while (b != 0) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Function to find modular inverse
long long modInverse(long long a, long long m) {
    a = a % m;
    for (long long x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return -1; // Error in case no modular inverse found
}

// Function to perform modular exponentiation
long long power(long long base, long long exp, long long mod) {
    long long result = 1;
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

// Function to generate public and private keys
void generateKeys(long long *publicKey, long long *privateKey, long long *n) {
    long long p = 61; // Example prime P
    long long q = 53; // Example prime Q
    *n = p * q; // Calculate n
    long long phi = (p - 1) * (q - 1); // Calculate phi(n)

    *publicKey = 17; // Select e
    while (gcd(*publicKey, phi) != 1) {
        (*publicKey)++;
    }

    // Calculate d (private key) using modular inverse
    *privateKey = modInverse(*publicKey, phi);
}

// Function to encrypt plaintext using public key
long long encrypt(long long plainText, long long publicKey, long long n) {
    return power(plainText, publicKey, n); // Encryption: C = P^e mod n
}

// Function to decrypt ciphertext using private key
long long decrypt(long long cipherText, long long privateKey, long long n) {
    return power(cipherText, privateKey, n); // Decryption: P = C^d mod n
}