//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

long gcd(long a, long b) {
    while (b != 0) {
        long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

long mod_inverse(long a, long m) {
    long m0 = m, t, q;
    long x0 = 0, x1 = 1;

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

long power_mod(long base, long exp, long mod) {
    long result = 1;
    base = base % mod;

    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;

        exp = exp >> 1; 
        base = (base * base) % mod;
    }
    return result;
}

void generate_keys(long *e, long *d, long *n) {
    long p = 61; // Prime number
    long q = 53; // Another prime number
    long phi = (p - 1) * (q - 1);
    *n = p * q;

    *e = 3; // Using a small prime number as public exponent
    while (gcd(*e, phi) != 1)
        (*e)++;

    *d = mod_inverse(*e, phi);
}

void encrypt(long e, long n, long message, long *ciphertext) {
    *ciphertext = power_mod(message, e, n);
}

void decrypt(long d, long n, long ciphertext, long *message) {
    *message = power_mod(ciphertext, d, n);
}

int main() {
    long e, d, n;
    long message = 42; // The message to be encrypted
    long ciphertext;

    printf("RSA Public-Key Cryptography Implementation\n");
    printf("==========================================\n");

    // Generate the public and private keys
    generate_keys(&e, &d, &n);
    printf("Public Key (e, n): (%ld, %ld)\n", e, n);
    printf("Private Key (d, n): (%ld, %ld)\n", d, n);

    // Encrypt the message
    printf("Message to Encrypt: %ld\n", message);
    encrypt(e, n, message, &ciphertext);
    printf("Encrypted Message: %ld\n", ciphertext);

    // Decrypt the message
    long decrypted_message;
    decrypt(d, n, ciphertext, &decrypted_message);
    printf("Decrypted Message: %ld\n", decrypted_message);

    if (message == decrypted_message) {
        printf("Success! The decrypted message matches the original.\n");
    } else {
        printf("Failure! The decrypted message does not match.\n");
    }

    return 0;
}