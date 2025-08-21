//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Struct to hold the public and private keys
typedef struct {
    long long int n; // modulus for public key
    long long int e; // public exponent
} PublicKey;

typedef struct {
    long long int n; // modulus for private key
    long long int d; // private exponent
} PrivateKey;

// Function to compute gcd of two numbers
long long int gcd(long long int a, long long int b) {
    while (b != 0) {
        long long int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Function to compute modular exponentiation
long long int mod_exp(long long int base, long long int exp, long long int mod) {
    long long int result = 1;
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

// Function to find modular multiplicative inverse
long long int mod_inverse(long long int a, long long int m) {
    long long int m0 = m, t, q;
    long long int x0 = 0, x1 = 1;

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

// Function to generate public and private keys
void generate_keys(PublicKey *pub, PrivateKey *priv) {
    long long int p = 61; // A prime number
    long long int q = 53; // Another prime number
    long long int n = p * q; // Calculate n
    long long int phi = (p - 1) * (q - 1); // Calculate φ(n)

    pub->n = n; // Public key modulus
    pub->e = 17; // Public exponent (commonly chosen)

    // Calculate private exponent d
    priv->n = n; // Private key modulus is the same as public key
    priv->d = mod_inverse(pub->e, phi); // Compute d
}

// Function to encrypt a message using the public key
long long int encrypt(long long int message, PublicKey pub) {
    return mod_exp(message, pub.e, pub.n);
}

// Function to decrypt a message using the private key
long long int decrypt(long long int cipher, PrivateKey priv) {
    return mod_exp(cipher, priv.d, priv.n);
}

// Function to display keys
void display_keys(PublicKey pub, PrivateKey priv) {
    printf("Public Key: (n: %lld, e: %lld)\n", pub.n, pub.e);
    printf("Private Key: (n: %lld, d: %lld)\n", priv.n, priv.d);
}

int main() {
    PublicKey pub;
    PrivateKey priv;

    // Generate keys
    generate_keys(&pub, &priv);

    // Display generated keys
    display_keys(pub, priv);

    // Example message to encrypt
    long long int message = 65; // Example plaintext
    printf("Original Message: %lld\n", message);

    // Encrypt the message
    long long int cipher = encrypt(message, pub);
    printf("Encrypted Message: %lld\n", cipher);

    // Decrypt the message
    long long int decrypted = decrypt(cipher, priv);
    printf("Decrypted Message: %lld\n", decrypted);

    return 0;
}