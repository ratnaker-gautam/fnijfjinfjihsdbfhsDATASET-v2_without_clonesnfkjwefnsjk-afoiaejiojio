//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

#define MAX 256

// Function to calculate gcd
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to calculate modular exponentiation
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

// Function to generate a large prime number
int is_prime(int n) {
    if (n <= 1)
        return 0;
    for (int i = 2; i <= sqrt(n); i++)
        if (n % i == 0)
            return 0;
    return 1;
}

// Function to generate RSA keys
void generate_keys(int *e, int *d, int *n) {
    int p, q;
    srand(time(NULL));

    // Generate two distinct prime numbers p and q
    do {
        p = rand() % 100 + 50; // Random number between 50 and 149
    } while (!is_prime(p));

    do {
        q = rand() % 100 + 50; // Random number between 50 and 149
    } while (!is_prime(q) || p == q);

    *n = p * q;
    int phi = (p - 1) * (q - 1);

    // Choose e such that 1 < e < phi and gcd(e, phi) = 1
    for (*e = 2; *e < phi; (*e)++) {
        if (gcd(*e, phi) == 1)
            break;
    }

    // Calculate d such that (d * e) % phi = 1
    for (*d = 1; (*d * *e) % phi != 1; (*d)++);
}

// Function for RSA encryption
long long encrypt(int plaintext, int e, int n) {
    return power(plaintext, e, n);
}

// Function for RSA decryption
long long decrypt(long long ciphertext, int d, int n) {
    return power(ciphertext, d, n);
}

int main() {
    int e, d, n;
    generate_keys(&e, &d, &n);

    printf("RSA Public Key: (e=%d, n=%d)\n", e, n);
    printf("RSA Private Key: (d=%d)\n", d);

    int plaintext;
    printf("Enter an integer plaintext (0 to %d): ", n - 1);
    scanf("%d", &plaintext);

    if (plaintext < 0 || plaintext >= n) {
        printf("Plaintext must be between 0 and %d.\n", n - 1);
        return 1;
    }

    long long ciphertext = encrypt(plaintext, e, n);
    printf("Encrypted ciphertext: %lld\n", ciphertext);

    long long decryptedtext = decrypt(ciphertext, d, n);
    printf("Decrypted plaintext: %lld\n", decryptedtext);

    return 0;
}