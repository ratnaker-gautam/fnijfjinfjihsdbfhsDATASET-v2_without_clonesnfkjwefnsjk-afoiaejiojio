//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Function to calculate the greatest common divisor
int gcd(int a, int b) {
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Function to perform modular exponentiation
int mod_exp(int base, int exp, int mod) {
    int result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        exp = exp >> 1; // equivalent to exp / 2
        base = (base * base) % mod;
    }
    return result;
}

// Function to find a modular multiplicative inverse
int mod_inv(int a, int m) {
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return -1; // Inverse does not exist
}

// Function to generate RSA keys
void generate_keys(int *public_key, int *private_key, int *n) {
    int p = 61; // First prime
    int q = 53; // Second prime
    *n = p * q; // n = p * q

    int phi = (p - 1) * (q - 1); // Euler's Totient

    // Choose e
    int e = 3;
    while (gcd(e, phi) != 1) {
        e += 2; // e must be odd
    }
    
    // Calculate d
    int d = mod_inv(e, phi);

    *public_key = e;
    *private_key = d;
}

// Function to encrypt a message using public key
int encrypt(int message, int public_key, int n) {
    return mod_exp(message, public_key, n);
}

// Function to decrypt a message using private key
int decrypt(int cipher, int private_key, int n) {
    return mod_exp(cipher, private_key, n);
}

int main() {
    int public_key, private_key, n;

    // Generate RSA keys
    generate_keys(&public_key, &private_key, &n);
    
    printf("Public Key: %d, Private Key: %d, n: %d\n", public_key, private_key, n);

    // Example message to encrypt
    int message = 42; 
    printf("Original Message: %d\n", message);
    
    // Encrypting the message
    int cipher = encrypt(message, public_key, n);
    printf("Encrypted Message (Cipher): %d\n", cipher);
    
    // Decrypting the message
    int decrypted_message = decrypt(cipher, private_key, n);
    printf("Decrypted Message: %d\n", decrypted_message);

    return 0;
}