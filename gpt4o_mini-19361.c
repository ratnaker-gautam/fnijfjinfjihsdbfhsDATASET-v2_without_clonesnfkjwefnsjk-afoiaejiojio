//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

// Function to compute gcd of two numbers
int gcd(int a, int b) {
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Function to compute modular exponentiation
int mod_exp(int base, int exp, int mod) {
    int result = 1;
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

// Function to find modular inverse using Extended Euclidean Algorithm
int mod_inverse(int a, int m) {
    int m0 = m, t, q;
    int x0 = 0, x1 = 1;

    if (m == 1) return 0;

    while (a > 1) {
        q = a / m;
        t = m;
        m = a % m, a = t;
        t = x0;

        x0 = x1 - q * x0;
        x1 = t;
    }

    if (x1 < 0) x1 += m0;

    return x1;
}

// Function to generate public and private keys
void generate_keys(int *e, int *d, int *n) {
    int p = 61; // A prime number
    int q = 53; // Another prime number

    *n = p * q; // n = pq
    int phi_n = (p - 1) * (q - 1); // φ(n) = (p-1)(q-1)

    // Choose e such that 1 < e < φ(n), and gcd(e, φ(n)) = 1
    *e = 17; // Public exponent

    // Calculate d, the modular multiplicative inverse of e
    *d = mod_inverse(*e, phi_n);
}

// Function to encrypt the message
int encrypt(int message, int e, int n) {
    return mod_exp(message, e, n);
}

// Function to decrypt the message
int decrypt(int cipher, int d, int n) {
    return mod_exp(cipher, d, n);
}

// Main function to run the RSA program
int main() {
    // Initialization of keys and message
    int e, d, n;
    generate_keys(&e, &d, &n);

    printf("Public Key: (e: %d, n: %d)\n", e, n);
    printf("Private Key: (d: %d, n: %d)\n", d, n);

    // Message to be encrypted
    int message = 42; // You can change this
    printf("Original Message: %d\n", message);

    // Encrypting the message
    int cipher = encrypt(message, e, n);
    printf("Encrypted Message (Cipher Text): %d\n", cipher);

    // Decrypting the message
    int decrypted = decrypt(cipher, d, n);
    printf("Decrypted Message: %d\n", decrypted);

    // Validate the decryption goes back to original message
    if (message == decrypted) {
        printf("Success! The decrypted message matches the original message.\n");
    } else {
        printf("Oops! The decrypted message does not match the original message.\n");
    }

    return 0;
}