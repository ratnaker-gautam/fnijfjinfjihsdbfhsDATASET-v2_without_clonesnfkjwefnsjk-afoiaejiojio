//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX 1000

// Function to calculate GCD
int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Function to find modulo inverse
int modInverse(int a, int m) {
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return -1;
}

// Function to perform modular exponentiation
long long powerMod(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2) {
            result = (result * base) % mod;
        }
        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return result;
}

// Function to generate public-private key pair
void generateKeys(int *e, int *d, int *n) {
    int p = 61, q = 53; // Typically these should be larger primes
    *n = p * q;
    int phi = (p - 1) * (q - 1);
    
    // Choose e
    *e = 17; // Common practice to choose e
    while (gcd(phi, *e) != 1) {
        (*e)++;
    }
    
    // Calculate d
    *d = modInverse(*e, phi);
}

// Function to encrypt plaintext
long long encrypt(int plaintext, int e, int n) {
    return powerMod(plaintext, e, n);
}

// Function to decrypt ciphertext
long long decrypt(long long ciphertext, int d, int n) {
    return powerMod(ciphertext, d, n);
}

int main() {
    int e, d, n;
    generateKeys(&e, &d, &n);

    printf("Public Key (e, n): (%d, %d)\n", e, n);
    printf("Private Key (d): %d\n\n", d);

    int plaintext;
    printf("Enter an integer to encrypt (0-%d): ", n-1);
    scanf("%d", &plaintext);

    if (plaintext < 0 || plaintext >= n) {
        printf("Invalid plaintext! Must be between 0 and %d.\n", n-1);
        return 1;
    }

    long long ciphertext = encrypt(plaintext, e, n);
    printf("Encrypted: %lld\n", ciphertext);

    long long decrypted = decrypt(ciphertext, d, n);
    printf("Decrypted: %lld\n", decrypted);

    return 0;
}