//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

long gcd(long a, long b) {
    while (b != 0) {
        long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

long mod_inverse(long a, long m) {
    for (long x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return -1; // Should not happen if inputs are valid
}

void generate_keys(long *public_key, long *private_key, long *n) {
    long p = 61; // A prime number
    long q = 53; // Another prime number
    *n = p * q; // n = pq
    long phi = (p - 1) * (q - 1); // Euler's totient function

    // Choose e
    long e;
    for (e = 2; e < phi; e++) {
        if (gcd(e, phi) == 1) {
            break; // e must be coprime to phi
        }
    }

    // Compute d
    *private_key = mod_inverse(e, phi);
    *public_key = e;
}

long encrypt(long plaintext, long public_key, long n) {
    long cipher = 1;
    for (long i = 0; i < public_key; i++) {
        cipher = (cipher * plaintext) % n; // modular exponentiation
    }
    return cipher;
}

long decrypt(long ciphertext, long private_key, long n) {
    long plaintext = 1;
    for (long i = 0; i < private_key; i++) {
        plaintext = (plaintext * ciphertext) % n; // modular exponentiation
    }
    return plaintext;
}

int main() {
    long public_key, private_key, n;

    // Generate public and private keys
    generate_keys(&public_key, &private_key, &n);

    printf("Public Key: (%ld, %ld)\n", public_key, n);
    printf("Private Key: (%ld, %ld)\n", private_key, n);

    // Encryption example
    long plaintext;
    printf("Enter a number to encrypt (less than %ld): ", n);
    scanf("%ld", &plaintext);
    if (plaintext >= n) {
        printf("Plaintext must be less than %ld\n", n);
    } else {
        long ciphertext = encrypt(plaintext, public_key, n);
        printf("Ciphertext: %ld\n", ciphertext);

        // Decryption example
        long decrypted = decrypt(ciphertext, private_key, n);
        printf("Decrypted: %ld\n", decrypted);
    }

    return 0;
}