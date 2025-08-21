//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to compute GCD
int gcd(int a, int b) {
    return (b == 0) ? a : gcd(b, a % b);
}

// Function to compute modular exponentiation
int mod_exp(int base, int exp, int mod) {
    if (mod == 1) return 0;
    int result = 1;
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

// Function to find modular inverse
int mod_inverse(int e, int phi) {
    for (int x = 1; x < phi; x++) {
        if ((e * x) % phi == 1) {
            return x;
        }
    }
    return -1; // Should never happen for valid e
}

// Function to generate RSA key pair
void generate_keys(int *public_key, int *private_key, int *n) {
    int p = 61; // Replace with a random prime
    int q = 53; // Replace with a random prime

    *n = p * q;
    int phi = (p - 1) * (q - 1);

    int e = 3; // Common choice for e
    while (gcd(e, phi) != 1) {
        e++;
    }

    int d = mod_inverse(e, phi);
    *public_key = e;
    *private_key = d;
}

// Function to encrypt message
int encrypt(int message, int e, int n) {
    return mod_exp(message, e, n);
}

// Function to decrypt message
int decrypt(int ciphertext, int d, int n) {
    return mod_exp(ciphertext, d, n);
}

// Function to demonstrate RSA
void rsa_demo() {
    int public_key, private_key, n;
    generate_keys(&public_key, &private_key, &n);
    
    printf("Public Key: (%d, %d)\n", public_key, n);
    printf("Private Key: (%d, %d)\n", private_key, n);

    int message;
    printf("Enter a message to encrypt (integer): ");
    scanf("%d", &message);

    int encrypted = encrypt(message, public_key, n);
    printf("Encrypted message: %d\n", encrypted);

    int decrypted = decrypt(encrypted, private_key, n);
    printf("Decrypted message: %d\n", decrypted);
}

int main() {
    rsa_demo();
    return 0;
}