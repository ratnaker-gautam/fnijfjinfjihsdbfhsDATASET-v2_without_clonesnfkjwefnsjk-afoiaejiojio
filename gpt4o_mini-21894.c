//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

// Function to calculate gcd of two numbers
int gcd(int a, int b) {
    return (b == 0) ? a : gcd(b, a % b);
}

// Function to find modular inverse
int modInverse(int a, int m) {
    a = a % m;
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1)
            return x;
    }
    return -1; // Inverse doesn't exist
}

// Function to calculate power modulo
long long power(long long x, unsigned long long y, unsigned long long p) {
    long long res = 1; // Initialize result
    x = x % p; // Update x if it is more than or equal to p
    while (y > 0) {
        if (y & 1) // If y is odd, multiply x with the result
            res = (res * x) % p;
        y = y >> 1; // y = y/2
        x = (x * x) % p; // Change x to x^2
    }
    return res;
}

// Function to generate a prime number (simple trial division method)
int isPrime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}

// Function to find next prime number
int nextPrime(int start) {
    while (!isPrime(start)) {
        start++;
    }
    return start;
}

// Function to generate RSA keys
void generateKeys(int *e, int *d, int *n) {
    int p = nextPrime(rand() % 100 + 50);
    int q = nextPrime(rand() % 100 + 50);
    
    *n = p * q; // modulus for public and private keys
    int phi = (p - 1) * (q - 1); // totient

    // Choose e such that e and phi are coprime
    *e = 3;
    while (gcd(*e, phi) != 1) {
        (*e) += 2; // Try odd numbers
    }

    // Calculate d, the mod inverse of e
    *d = modInverse(*e, phi);
}

// Function to encrypt plain text
long long encrypt(long long plain_text, int e, int n) {
    return power(plain_text, e, n);
}

// Function to decrypt cipher text
long long decrypt(long long cipher_text, int d, int n) {
    return power(cipher_text, d, n);
}

int main() {
    srand(time(0)); // Seed for random number generation
    int e, d, n;

    // Generate keys
    generateKeys(&e, &d, &n);
    printf("Public Key: (e: %d, n: %d)\n", e, n);
    printf("Private Key: (d: %d)\n", d);

    char message[256];
    printf("Enter a message (numeric, less than %d): ", n);
    fgets(message, sizeof(message), stdin);
    long long plain_text = atoll(message);
    
    if (plain_text >= n) {
        printf("Error: Message must be less than n.\n");
        return 1;
    }

    // Encrypt the message
    long long cipher_text = encrypt(plain_text, e, n);
    printf("Encrypted Message: %lld\n", cipher_text);

    // Decrypt the message
    long long decrypted_text = decrypt(cipher_text, d, n);
    printf("Decrypted Message: %lld\n", decrypted_text);

    return 0;
}