//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function to calculate gcd of two numbers
int gcd(int a, int b) {
    return (b == 0) ? a : gcd(b, a % b);
}

// Function to find modular inverse using extended Euclidean algorithm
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

// Function to check primality of a number
int is_prime(int n) {
    if (n <= 1) return 0;
    if (n <= 3) return 1;
    if (n % 2 == 0 || n % 3 == 0) return 0;

    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return 0;
    }
    return 1;
}

// Function to generate a random prime number
int generate_random_prime(int lower, int upper) {
    int prime;
    do {
        prime = rand() % (upper - lower + 1) + lower;
    } while (!is_prime(prime));
    return prime;
}

// Generates public and private keys
void generate_keys(int *e, int *d, int *n) {
    int p = generate_random_prime(100, 200);
    int q = generate_random_prime(100, 200);
    
    *n = p * q;
    int phi = (p - 1) * (q - 1);

    // Choose e
    *e = 3;
    while (gcd(*e, phi) != 1) {
        (*e) += 2; // Increment e to be odd
    }

    // Calculate d
    *d = mod_inverse(*e, phi);
}

// Function to encrypt a message
int encrypt(int message, int e, int n) {
    int result = 1;
    for (int i = 0; i < e; i++) {
        result = (result * message) % n;
    }
    return result;
}

// Function to decrypt a message
int decrypt(int cipher, int d, int n) {
    int result = 1;
    for (int i = 0; i < d; i++) {
        result = (result * cipher) % n;
    }
    return result;
}

int main() {
    srand(time(0)); // Seed the random number generator

    int e, d, n;
    generate_keys(&e, &d, &n);

    printf("Public Key: (e: %d, n: %d)\n", e, n);
    printf("Private Key: (d: %d, n: %d)\n", d, n);

    int message = 42; // Message to be encrypted
    printf("Original Message: %d\n", message);

    int cipher = encrypt(message, e, n);
    printf("Encrypted Message: %d\n", cipher);

    int decrypted_message = decrypt(cipher, d, n);
    printf("Decrypted Message: %d\n", decrypted_message);

    return 0;
}