//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

typedef struct {
    unsigned long e;
    unsigned long d;
    unsigned long n;
} RSAKeyPair;

unsigned long gcd(unsigned long a, unsigned long b) {
    return b == 0 ? a : gcd(b, a % b);
}

unsigned long modInverse(unsigned long a, unsigned long m) {
    a %= m;
    for (unsigned long x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return 0; // Should never happen if inputs are valid
}

unsigned long powerMod(unsigned long base, unsigned long exp, unsigned long mod) {
    unsigned long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

void generateKeys(RSAKeyPair *keyPair) {
    unsigned long p = 61, q = 53; // Chosen primes
    unsigned long phi = (p - 1) * (q - 1);
    keyPair->n = p * q;

    // Shock! Choosing e
    keyPair->e = 17; // Common choice for e
    if (gcd(keyPair->e, phi) != 1) {
        printf("No! e must be coprime with phi! Exiting...\n");
        exit(EXIT_FAILURE);
    }

    // Shock! Calculating d
    keyPair->d = modInverse(keyPair->e, phi);
    if (keyPair->d == 0) {
        printf("Oh no! Failed to calculate d. Exiting...\n");
        exit(EXIT_FAILURE);
    }

    printf("Whoa! Keys generated: \n");
    printf("Public Key (e, n): (%lu, %lu)\n", keyPair->e, keyPair->n);
    printf("Private Key (d, n): (%lu, %lu)\n", keyPair->d, keyPair->n);
}

unsigned long encrypt(unsigned long plaintext, unsigned long e, unsigned long n) {
    return powerMod(plaintext, e, n);
}

unsigned long decrypt(unsigned long ciphertext, unsigned long d, unsigned long n) {
    return powerMod(ciphertext, d, n);
}

int main() {
    RSAKeyPair keyPair;
    printf("Welcome to the RSA Public-Key Algorithm Shock Show!\n");

    generateKeys(&keyPair);

    // Shock! The message to encrypt
    unsigned long message = 123; // Your secret message (number)
    printf("The plain message is: %lu\n", message);

    unsigned long encrypted = encrypt(message, keyPair.e, keyPair.n);
    printf("Oh wow! The encrypted message is: %lu\n", encrypted);

    unsigned long decrypted = decrypt(encrypted, keyPair.d, keyPair.n);
    printf("Unbelievable! The decrypted message is: %lu\n", decrypted);

    if (message == decrypted) {
        printf("Yes! The decrypted message matches the original!\n");
    } else {
        printf("Oh no! Something went wrong! The messages do not match!\n");
    }

    printf("Thanks for watching the RSA Public-Key Algorithm Shock Show!\n");
    return 0;
}