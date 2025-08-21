//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

// Function prototypes
bool isPrime(int num);
int generateRandomPrime(int lower, int upper);
int gcd(int a, int b);
int modInverse(int a, int m);
int encrypt(int msg, int e, int n);
int decrypt(int cipher, int d, int n);
void rsa(int *publicKey, int *privateKey, int *n);

// Check if a number is prime
bool isPrime(int num) {
    if (num <= 1) return false;
    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) return false;
    }
    return true;
}

// Generate a random prime number within a range
int generateRandomPrime(int lower, int upper) {
    int num = (rand() % (upper - lower)) + lower;
    if (isPrime(num)) {
        return num;
    }
    return generateRandomPrime(lower, upper);
}

// Calculate GCD of two numbers
int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

// Calculate modular inverse using Extended Euclidean algorithm
int modInverse(int a, int m) {
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1) return x;
    }
    return -1;
}

// Encrypt the message
int encrypt(int msg, int e, int n) {
    return (int)pow(msg, e) % n;
}

// Decrypt the cipher
int decrypt(int cipher, int d, int n) {
    return (int)pow(cipher, d) % n;
}

// Generate RSA public and private keys
void rsa(int *publicKey, int *privateKey, int *n) {
    int p = generateRandomPrime(50, 100);
    int q = generateRandomPrime(50, 100);
    *n = p * q;
    int phi = (p - 1) * (q - 1);  // Totient function

    int e;
    do {
        e = rand() % (phi - 2) + 2;  // e should be 1 < e < phi
    } while (gcd(e, phi) != 1); // Ensure e and phi(n) are coprime

    *publicKey = e; // Public key exponent

    *privateKey = modInverse(e, phi); // Calculate private key using modular inverse
}

// Main function to test RSA encryption and decryption
int main() {
    srand((unsigned int)time(NULL));

    int publicKey, privateKey, n;
    rsa(&publicKey, &privateKey, &n);

    printf("Public Key (e, n): (%d, %d)\n", publicKey, n);
    printf("Private Key (d): %d\n", privateKey);

    // Example message
    int message = 42;
    printf("Original Message: %d\n", message);

    // Encrypting the message
    int cipher = encrypt(message, publicKey, n);
    printf("Encrypted Message: %d\n", cipher);

    // Decrypting the message
    int decryptedMessage = decrypt(cipher, privateKey, n);
    printf("Decrypted Message: %d\n", decryptedMessage);

    return 0;
}