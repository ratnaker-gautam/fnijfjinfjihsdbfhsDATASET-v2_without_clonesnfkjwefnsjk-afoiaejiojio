//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX 4096 // Maximum key length
#define PUBLIC_KEY 1
#define PRIVATE_KEY 2

typedef struct {
    unsigned long long n; // Modulus
    unsigned long long e; // Public exponent
    unsigned long long d; // Private exponent
} RSAKeyPair;

unsigned long long gcd(unsigned long long a, unsigned long long b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

unsigned long long mod_inverse(unsigned long long a, unsigned long long m) {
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

unsigned long long power_mod(unsigned long long base, unsigned long long exponent, unsigned long long mod) {
    unsigned long long result = 1;
    base = base % mod;

    while (exponent > 0) {
        if ((exponent & 1) == 1) {
            result = (result * base) % mod;
        }
        exponent >>= 1;
        base = (base * base) % mod;
    }
    return result;
}

int is_prime(unsigned long long number) {
    if (number <= 1) return 0;
    if (number <= 3) return 1;

    if (number % 2 == 0 || number % 3 == 0) return 0;

    for (unsigned long long i = 5; i * i <= number; i += 6) {
        if (number % i == 0 || number % (i + 2) == 0) return 0;
    }
    return 1;
}

unsigned long long generate_prime(int bits) {
    unsigned long long prime;
    unsigned int found = 0;
    while (!found) {
        prime = rand() % (1 << bits);
        found = is_prime(prime);
    }
    return prime;
}

RSAKeyPair generate_keys(int bits) {
    RSAKeyPair keys;
    unsigned long long p, q, phi;

    // Generate two distinct prime numbers p and q
    p = generate_prime(bits);
    q = generate_prime(bits);
    while (p == q) {
        q = generate_prime(bits);
    }

    keys.n = p * q;
    phi = (p - 1) * (q - 1);

    // Public key exponent
    keys.e = 3; // Commonly used small prime number
    while (gcd(keys.e, phi) != 1) {
        keys.e += 2;
    }

    // Private key exponent
    keys.d = mod_inverse(keys.e, phi);

    return keys;
}

unsigned long long encrypt(unsigned long long message, RSAKeyPair keys) {
    return power_mod(message, keys.e, keys.n);
}

unsigned long long decrypt(unsigned long long cipher, RSAKeyPair keys) {
    return power_mod(cipher, keys.d, keys.n);
}

int main() {
    srand(time(NULL)); // Seed for randomness
    RSAKeyPair keys = generate_keys(8); // Generate keys with 8-bits prime numbers

    printf("Public Key: (n: %llu, e: %llu)\n", keys.n, keys.e);
    printf("Private Key: (d: %llu)\n", keys.d);

    unsigned long long message = 42; // Example message
    printf("Original Message: %llu\n", message);

    unsigned long long cipher = encrypt(message, keys);
    printf("Encrypted Message: %llu\n", cipher);

    unsigned long long decrypted_message = decrypt(cipher, keys);
    printf("Decrypted Message: %llu\n", decrypted_message);

    return 0;
}