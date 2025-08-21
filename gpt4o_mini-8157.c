//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 2048

// Function prototypes
unsigned long long gcd(unsigned long long a, unsigned long long b);
unsigned long long modInverse(unsigned long long a, unsigned long long m);
unsigned long long power(unsigned long long base, unsigned long long exp, unsigned long long mod);
void generateKeys(unsigned long long *e, unsigned long long *d, unsigned long long *n);
unsigned long long encrypt(unsigned long long message, unsigned long long e, unsigned long long n);
unsigned long long decrypt(unsigned long long ciphertext, unsigned long long d, unsigned long long n);
void displayKeys(unsigned long long e, unsigned long long d, unsigned long long n);

// Main function
int main() {
    unsigned long long e, d, n;
    generateKeys(&e, &d, &n);
    displayKeys(e, d, n);

    char input[MAX_SIZE];
    printf("Enter a message (numerical): ");
    fgets(input, sizeof(input), stdin);
    unsigned long long message = atoll(input);
    
    // Encryption
    unsigned long long ciphertext = encrypt(message, e, n);
    printf("Encrypted Message: %llu\n", ciphertext);
    
    // Decryption
    unsigned long long decryptedMessage = decrypt(ciphertext, d, n);
    printf("Decrypted Message: %llu\n", decryptedMessage);

    return 0;
}

// Function to compute the greatest common divisor
unsigned long long gcd(unsigned long long a, unsigned long long b) {
    return (b == 0) ? a : gcd(b, a % b);
}

// Function to compute modular inverse using Extended Euclidean Algorithm
unsigned long long modInverse(unsigned long long a, unsigned long long m) {
    unsigned long long m0 = m, y = 0, x = 1;
    if (m == 1) return 0;
    while (a > 1) {
        unsigned long long q = a / m;
        unsigned long long t = m;
        m = a % m, a = t;
        t = y;
        y = x - q * y;
        x = t;
    }
    if (x < 0) x += m0;
    return x;
}

// Function to perform modular exponentiation
unsigned long long power(unsigned long long base, unsigned long long exp, unsigned long long mod) {
    unsigned long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp & 1) result = (result * base) % mod;
        exp >>= 1;
        base = (base * base) % mod;
    }
    return result;
}

// Key generation function
void generateKeys(unsigned long long *e, unsigned long long *d, unsigned long long *n) {
    unsigned long long p = 61; // Prime 1
    unsigned long long q = 53; // Prime 2
    *n = p * q; // Modulus
    unsigned long long phi = (p - 1) * (q - 1); // Totient

    // Choose e such that 1 < e < phi and gcd(e, phi) = 1
    *e = 17; // A common choice

    // Compute d (multiplicative inverse of e modulo phi)
    *d = modInverse(*e, phi);
}

// Function to encrypt the message
unsigned long long encrypt(unsigned long long message, unsigned long long e, unsigned long long n) {
    return power(message, e, n);
}

// Function to decrypt the ciphertext
unsigned long long decrypt(unsigned long long ciphertext, unsigned long long d, unsigned long long n) {
    return power(ciphertext, d, n);
}

// Function to display the keys
void displayKeys(unsigned long long e, unsigned long long d, unsigned long long n) {
    printf("Public Key (e, n): (%llu, %llu)\n", e, n);
    printf("Private Key (d, n): (%llu, %llu)\n", d, n);
}