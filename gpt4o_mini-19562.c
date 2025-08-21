//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate GCD
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to compute modular exponentiation
int mod_exp(int base, int exp, int mod) {
    int result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;
        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return result;
}

// Function to find a prime number greater than a given number
int is_prime(int n) {
    if (n <= 1) return 0;
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) return 0;
    }
    return 1;
}

// Function to generate a random prime number
int random_prime(int start, int end) {
    int prime;
    do {
        prime = rand() % (end - start + 1) + start;
    } while (!is_prime(prime));
    return prime;
}

// RSA Key Generation
void generate_keys(int *e, int *d, int *n) {
    srand(time(0));
    int p = random_prime(10, 50);
    int q = random_prime(10, 50);
    *n = p * q;
    int phi = (p - 1) * (q - 1);

    // Choose e such that 1 < e < phi and gcd(e, phi) = 1
    do {
        *e = random_prime(2, phi - 1);
    } while (gcd(*e, phi) != 1);

    // Calculate d, the modular inverse of e mod phi
    for (*d = 1; (*d * *e) % phi != 1; (*d)++);
}

// RSA Encryption
int encrypt(int message, int e, int n) {
    return mod_exp(message, e, n);
}

// RSA Decryption
int decrypt(int cipher, int d, int n) {
    return mod_exp(cipher, d, n);
}

// Main function to demonstrate RSA
int main() {
    int e, d, n, message;
    printf("Generating RSA Keys...\n");
    generate_keys(&e, &d, &n);
    printf("Public Key (e, n): (%d, %d)\n", e, n);
    printf("Private Key (d): %d\n", d);

    printf("Enter a message to encrypt (as an integer): ");
    scanf("%d", &message);

    int encrypted = encrypt(message, e, n);
    printf("Encrypted Message: %d\n", encrypted);

    int decrypted = decrypt(encrypted, d, n);
    printf("Decrypted Message: %d\n", decrypted);

    if (decrypted == message) {
        printf("Success! The decrypted message matches the original.\n");
    } else {
        printf("Error: The decrypted message does not match the original.\n");
    }

    return 0;
}