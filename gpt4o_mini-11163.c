//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function prototypes
long gcd(long a, long b);
long mod_inverse(long a, long m);
long power(long base, long exp, long mod);
void generate_keys(long *e, long *d, long *n, long p, long q);
long encrypt(long plaintext, long e, long n);
long decrypt(long ciphertext, long d, long n);

int main() {
    long p, q;
    long n, e, d;
    char message[100];
    long encrypted, decrypted;

    // Choose two prime numbers
    p = 61; // Example prime number
    q = 53; // Example prime number

    // Generate public and private keys
    generate_keys(&e, &d, &n, p, q);

    printf("Public Key: (e: %ld, n: %ld)\n", e, n);
    printf("Private Key: (d: %ld, n: %ld)\n", d, n);

    // Input message
    printf("Enter message to encrypt (as a number): ");
    scanf("%ld", &encrypted);

    // Encrypt the message
    encrypted = encrypt(encrypted, e, n);
    printf("Encrypted message: %ld\n", encrypted);

    // Decrypt the message
    decrypted = decrypt(encrypted, d, n);
    printf("Decrypted message: %ld\n", decrypted);
    
    return 0;
}

// Function to calculate the greatest common divisor
long gcd(long a, long b) {
    while (b != 0) {
        long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Function to calculate modular inverse
long mod_inverse(long a, long m) {
    a = a % m;
    for (long x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return -1; // Inverse doesn't exist
}

// Function to perform modular exponentiation
long power(long base, long exp, long mod) {
    long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

// Function to generate public and private keys
void generate_keys(long *e, long *d, long *n, long p, long q) {
    *n = p * q;              // n = p * q
    long phi = (p - 1) * (q - 1); // Euler's Totient function

    // Choose e
    *e = 3; // Starting with a small prime number
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }
    
    // Calculate d
    *d = mod_inverse(*e, phi);
}

// Function to encrypt a message
long encrypt(long plaintext, long e, long n) {
    return power(plaintext, e, n);
}

// Function to decrypt a message
long decrypt(long ciphertext, long d, long n) {
    return power(ciphertext, d, n);
}