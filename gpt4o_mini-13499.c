//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to compute gcd of two numbers
long long gcd(long long a, long long b) {
    while (b != 0) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Power function to compute base^exp % mod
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

// Function to find modular inverse of a
long long mod_inverse(long long a, long long m) {
    a = a % m;
    for (long long x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return 0; // Should never reach here if m is prime
}

// Function to generate RSA keys
void generate_keys(long long *e, long long *d, long long *n) {
    long long p = 61; // Example prime number
    long long q = 53; // Example prime number
    *n = p * q;
    long long phi = (p - 1) * (q - 1);

    // Choose e
    *e = 17; // Example value for e
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }

    // Calculate d
    *d = mod_inverse(*e, phi);
}

// Function to encrypt a message
long long encrypt(long long message, long long e, long long n) {
    return power(message, e, n);
}

// Function to decrypt a message
long long decrypt(long long ciphertext, long long d, long long n) {
    return power(ciphertext, d, n);
}

// Main function
int main() {
    long long e, d, n;
    generate_keys(&e, &d, &n);

    printf("Public Key: (e: %lld, n: %lld)\n", e, n);
    printf("Private Key: (d: %lld)\n", d);

    long long message;
    printf("Enter a message (numerical): ");
    scanf("%lld", &message);

    long long ciphertext = encrypt(message, e, n);
    printf("Encrypted message: %lld\n", ciphertext);

    long long decrypted_message = decrypt(ciphertext, d, n);
    printf("Decrypted message: %lld\n", decrypted_message);

    return 0;
}