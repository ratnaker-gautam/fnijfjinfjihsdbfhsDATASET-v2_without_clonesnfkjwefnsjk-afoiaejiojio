//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compute power with modular arithmetic
long long power(long long x, long long y, long long p) {
    long long res = 1;
    x = x % p;
    while (y > 0) {
        if (y & 1)  // If y is odd, multiply x with result
            res = (res * x) % p;
        y = y >> 1; // y = y / 2
        x = (x * x) % p; // Change x to x^2
    }
    return res;
}

// Function to compute gcd
long long gcd(long long a, long long b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to find modulo inverse of a using extended Euclidean algorithm
long long modInverse(long long a, long long m) {
    long long m0 = m, t, q;
    long long x0 = 0, x1 = 1;

    if (m == 1)
        return 0;

    // Applying extended Euclid algorithm
    while (a > 1) {
        q = a / m;
        t = m;

        m = a % m;
        a = t;
        t = x0;

        x0 = x1 - q * x0;
        x1 = t;
    }

    // Make x1 positive
    if (x1 < 0)
        x1 += m0;

    return x1;
}

// Function to generate keys
void generateKeys(long long* e, long long* d, long long* n) {
    // Simple primes
    long long p = 61;
    long long q = 53;

    // Compute n
    *n = p * q;

    // Compute phi(n)
    long long phi = (p - 1) * (q - 1);

    // Choose e
    *e = 17; // 17 is a commonly used prime

    // Compute d
    *d = modInverse(*e, phi);
}

// Function to encrypt a message
long long encrypt(long long msg, long long e, long long n) {
    return power(msg, e, n);
}

// Function to decrypt a message
long long decrypt(long long msg, long long d, long long n) {
    return power(msg, d, n);
}

// Function to convert character to numerical value
long long charToNum(char c) {
    return (long long)c;
}

// Function to convert numerical value to character
char numToChar(long long num) {
    return (char)num;
}

// Main function
int main() {
    long long e, d, n;
    generateKeys(&e, &d, &n);

    printf("Public key (e, n): (%lld, %lld)\n", e, n);
    printf("Private key (d, n): (%lld, %lld)\n", d, n);

    char message[100];
    printf("Enter a message to encrypt (max 99 characters): ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = 0; // Remove newline character

    long long encrypted[100];
    long long decrypted[100];
    int len = strlen(message);

    // Encrypt the message
    for (int i = 0; i < len; i++) {
        encrypted[i] = encrypt(charToNum(message[i]), e, n);
        printf("Encrypted character %c -> %lld\n", message[i], encrypted[i]);
    }

    // Decrypt the message
    for (int i = 0; i < len; i++) {
        decrypted[i] = decrypt(encrypted[i], d, n);
        printf("Decrypted value %lld -> %c\n", encrypted[i], numToChar(decrypted[i]));
    }

    // Print decrypted message
    printf("Decrypted message: ");
    for (int i = 0; i < len; i++) {
        printf("%c", numToChar(decrypted[i]));
    }
    printf("\n");

    return 0;
}