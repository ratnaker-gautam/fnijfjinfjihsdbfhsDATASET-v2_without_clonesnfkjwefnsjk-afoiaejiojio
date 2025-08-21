//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

// Function to calculate GCD
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to compute modular exponentiation
long long mod_exp(long long base, long long exp, long long mod) {
    long long res = 1;
    while (exp > 0) {
        if (exp % 2 == 1) {
            res = (res * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    return res;
}

// Function to generate a random prime number (simple version)
int is_prime(int n) {
    if (n <= 1) return 0;
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0)
            return 0;
    }
    return 1;
}

int generate_random_prime(int lower, int upper) {
    int prime;
    do {
        prime = rand() % (upper - lower) + lower;
    } while (!is_prime(prime));
    return prime;
}

// Function to generate RSA keys
void generate_keys(int *e, int *d, int *n) {
    srand(time(0));
    int p = generate_random_prime(61, 138);  // Random prime between 61 and 138
    int q = generate_random_prime(61, 138);  // Random prime between 61 and 138

    *n = p * q; 
    int phi = (p - 1) * (q - 1); 

    // Choose e such that it is coprime with phi
    do {
        *e = rand() % (phi - 2) + 2; // e is typically chosen to be small and >1
    } while (gcd(*e, phi) != 1);

    // Calculate d, the modular multiplicative inverse of e mod phi
    for (*d = 1; (*d * *e) % phi != 1; (*d)++);
}

// Function to encrypt with public key
long long encrypt(int e, int n, int plaintext) {
    return mod_exp(plaintext, e, n);
}

// Function to decrypt with private key
long long decrypt(int d, int n, long long ciphertext) {
    return mod_exp(ciphertext, d, n);
}

// Function to display keys
void display_keys(int e, int d, int n) {
    printf("Public Key: (e: %d, n: %d)\n", e, n);
    printf("Private Key: (d: %d, n: %d)\n", d, n);
}

int main() {
    int e, d, n;
    generate_keys(&e, &d, &n);
    display_keys(e, d, n);

    int plaintext;
    printf("Enter a number to encrypt: ");
    scanf("%d", &plaintext);

    long long ciphertext = encrypt(e, n, plaintext);
    printf("Encrypted message: %lld\n", ciphertext);

    long long decrypted = decrypt(d, n, ciphertext);
    printf("Decrypted message: %lld\n", decrypted);

    return 0;
}