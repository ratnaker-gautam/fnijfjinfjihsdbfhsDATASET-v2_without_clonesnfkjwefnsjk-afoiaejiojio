//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Function to calculate GCD of two numbers
int gcd(int a, int b) {
    return (b == 0) ? a : gcd(b, a % b);
}

// Function to perform modular exponentiation
long long mod_exp(long long base, long long exp, long long mod) {
    long long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

// Function to compute modular inverse
long long mod_inverse(int e, int phi) {
    int m0 = phi, t, q;
    long long x0 = 0, x1 = 1;

    if (phi == 1)
        return 0;

    while (e > 1) {
        q = e / phi;
        t = phi;

        phi = e % phi;
        e = t;
        t = x0;

        x0 = x1 - q * x0;
        x1 = t;
    }

    if (x1 < 0) {
        x1 += m0;
    }

    return x1;
}

// Function to generate keys for RSA algorithm
void generate_keys(int *publicKey, int *privateKey, int *n) {
    int p = 61; // sample prime
    int q = 53; // sample prime
    *n = p * q;
    int phi = (p - 1) * (q - 1);

    *publicKey = 17; // sample public exponent
    if (gcd(*publicKey, phi) != 1) {
        fprintf(stderr, "Public exponent is not coprime to phi.\n");
        exit(EXIT_FAILURE);
    }

    *privateKey = mod_inverse(*publicKey, phi);
}

// Function to encrypt plaintext using public key
long long encrypt(long long plaintext, int publicKey, int n) {
    return mod_exp(plaintext, publicKey, n);
}

// Function to decrypt ciphertext using private key
long long decrypt(long long ciphertext, int privateKey, int n) {
    return mod_exp(ciphertext, privateKey, n);
}

// Function to display a shape-shifting output
void display_shape(const char *text) {
    for (int i = 0; i < 5; i++) {
        printf("\n");
        for (int j = 0; j <= i; j++) {
            printf(" ");
        }
        printf("%s", text);
    }
    for (int i = 4; i >= 0; i--) {
        printf("\n");
        for (int j = 0; j <= i; j++) {
            printf(" ");
        }
        printf("%s", text);
    }
}

// Main function to run the RSA implementation
int main() {
    int publicKey, privateKey, n;
    generate_keys(&publicKey, &privateKey, &n);

    printf("Public Key: (e: %d, n: %d)\n", publicKey, n);
    printf("Private Key: (d: %d, n: %d)\n", privateKey, n);

    // Example usage
    long long plaintext = 123; // Sample plaintext
    long long ciphertext = encrypt(plaintext, publicKey, n);
    long long decrypted = decrypt(ciphertext, privateKey, n);

    printf("Plaintext: %lld\n", plaintext);
    printf("Ciphertext: %lld\n", ciphertext);
    printf("Decrypted text: %lld\n", decrypted);

    // Display a creative shape
    display_shape("RSA Shape");

    return 0;
}