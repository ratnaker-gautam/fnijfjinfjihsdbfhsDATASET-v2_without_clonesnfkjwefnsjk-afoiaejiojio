//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

uint64_t gcd(uint64_t a, uint64_t b) {
    while (b != 0) {
        uint64_t t = b;
        b = a % b;
        a = t;
    }
    return a;
}

uint64_t mod_inverse(uint64_t a, uint64_t m) {
    uint64_t m0 = m, t, q;
    uint64_t x0 = 0, x1 = 1;

    if (m == 1)
        return 0;

    while (a > 1) {
        q = a / m;
        t = m;
        m = a % m;
        a = t;
        t = x0;

        x0 = x1 - q * x0;
        x1 = t;
    }

    if (x1 < 0)
        x1 += m0;

    return x1;
}

uint64_t power_mod(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1;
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

void generate_keys(uint64_t *e, uint64_t *d, uint64_t *n) {
    uint64_t p = 61; // Example prime
    uint64_t q = 53; // Example prime
    *n = p * q; // n is the product of primes

    uint64_t phi = (p - 1) * (q - 1); // Euler's totient

    // Find e such that 1 < e < phi and gcd(e, phi) = 1
    *e = 3;
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }

    // Compute d, the modular inverse of e modulo phi
    *d = mod_inverse(*e, phi);
}

int main() {
    uint64_t e, d, n;
    generate_keys(&e, &d, &n);

    printf("Public Key: (e: %llu, n: %llu)\n", e, n);
    printf("Private Key: (d: %llu, n: %llu)\n", d, n);

    // Example message to encrypt
    uint64_t message = 42; // Example message
    printf("Original Message: %llu\n", message);

    // Encrypting the message
    uint64_t encrypted_message = power_mod(message, e, n);
    printf("Encrypted Message: %llu\n", encrypted_message);

    // Decrypting the message
    uint64_t decrypted_message = power_mod(encrypted_message, d, n);
    printf("Decrypted Message: %llu\n", decrypted_message);

    return 0;
}