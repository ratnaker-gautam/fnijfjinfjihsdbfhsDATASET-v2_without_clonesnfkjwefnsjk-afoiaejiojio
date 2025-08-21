//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to calculate GCD
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to compute modular exponentiation
long long power(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;

    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;
        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return result;
}

// Function to find modular multiplicative inverse
long long modInverse(int a, int m) {
    for (int x = 1; x < m; x++) {
        if (((a * x) % m) == 1)
            return x;
    }
    return 0;
}

// Function to generate RSA keys
void generateKeys(int *e, int *d, int *n) {
    int p = 61; // First prime
    int q = 53; // Second prime
    *n = p * q; 
    int phi = (p - 1) * (q - 1); 

    // Choose e such that e is coprime to phi
    for (*e = 2; *e < phi; (*e)++) {
        if (gcd(*e, phi) == 1) 
            break;
    }

    // Compute d
    *d = modInverse(*e, phi);
}

// Function to encrypt plaintext
long long encrypt(int message, int e, int n) {
    return power(message, e, n);
}

// Function to decrypt ciphertext
long long decrypt(long long ciphertext, int d, int n) {
    return power(ciphertext, d, n);
}

int main() {
    int e, d, n;
    generateKeys(&e, &d, &n);
    
    printf("Public Key: (e: %d, n: %d)\n", e, n);
    printf("Private Key: (d: %d, n: %d)\n\n", d, n);

    int message;
    printf("Enter a message to encrypt (as an integer): ");
    scanf("%d", &message);

    long long encrypted_message = encrypt(message, e, n);
    printf("Encrypted message: %lld\n", encrypted_message);

    long long decrypted_message = decrypt(encrypted_message, d, n);
    printf("Decrypted message: %lld\n", decrypted_message);

    return 0;
}