//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    unsigned long long e; // Public exponent
    unsigned long long n; // Modulus
} PublicKey;

typedef struct {
    unsigned long long d; // Private exponent
    unsigned long long n; // Modulus
} PrivateKey;

// Function to compute gcd of two numbers
unsigned long long gcd(unsigned long long a, unsigned long long b) {
    return b == 0 ? a : gcd(b, a % b);
}

// Function to find modular inverse
unsigned long long modInverse(unsigned long long a, unsigned long long m) {
    for (unsigned long long x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return 0; // Cannot find modular inverse
}

// Function to generate prime numbers using the Sieve of Eratosthenes
void generatePrimes(unsigned long long *primes, int max) {
    int isPrime[max + 1];
    for (int i = 0; i <= max; i++)
        isPrime[i] = 1;

    for (int p = 2; p * p <= max; p++) {
        if (isPrime[p]) {
            for (int i = p * p; i <= max; i += p)
                isPrime[i] = 0;
        }
    }

    int count = 0;
    for (int p = 2; p <= max; p++) {
        if (isPrime[p])
            primes[count++] = p;
    }
}

// Function to generate RSA key pair
void generateKeyPair(PublicKey *pubKey, PrivateKey *privKey) {
    unsigned long long primes[100];
    generatePrimes(primes, 500);
    
    unsigned long long p = primes[rand() % 100];
    unsigned long long q = primes[rand() % 100];
    
    unsigned long long n = p * q;
    unsigned long long phi = (p - 1) * (q - 1);
    
    unsigned long long e = 3; // Starting with a small prime for e
    while (gcd(e, phi) != 1) {
        e += 2; // Increment e until we find one coprime with phi
    }

    unsigned long long d = modInverse(e, phi);
    
    pubKey->e = e;
    pubKey->n = n;
    privKey->d = d;
    privKey->n = n;
}

// Function to encrypt plaintext
unsigned long long encrypt(unsigned long long plaintext, PublicKey pubKey) {
    unsigned long long ciphertext = 1;
    for (unsigned long long i = 0; i < pubKey.e; i++) {
        ciphertext = (ciphertext * plaintext) % pubKey.n;
    }
    return ciphertext;
}

// Function to decrypt ciphertext
unsigned long long decrypt(unsigned long long ciphertext, PrivateKey privKey) {
    unsigned long long plaintext = 1;
    for (unsigned long long i = 0; i < privKey.d; i++) {
        plaintext = (plaintext * ciphertext) % privKey.n;
    }
    return plaintext;
}

int main() {
    srand(time(NULL));

    PublicKey pubKey;
    PrivateKey privKey;
    
    // Generate key pair
    generateKeyPair(&pubKey, &privKey);
    
    printf("Public Key: (e: %llu, n: %llu)\n", pubKey.e, pubKey.n);
    printf("Private Key: (d: %llu, n: %llu)\n", privKey.d, privKey.n);
    
    unsigned long long plaintext;
    printf("Enter a number to encrypt: ");
    scanf("%llu", &plaintext);
    
    // Encrypt the plaintext
    unsigned long long ciphertext = encrypt(plaintext, pubKey);
    printf("Encrypted message: %llu\n", ciphertext);
    
    // Decrypt the ciphertext
    unsigned long long decrypted = decrypt(ciphertext, privKey);
    printf("Decrypted message: %llu\n", decrypted);
    
    return 0;
}