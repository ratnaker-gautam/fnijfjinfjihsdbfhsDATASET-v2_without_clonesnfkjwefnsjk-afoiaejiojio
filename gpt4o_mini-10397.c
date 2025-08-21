//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

// Function to calculate gcd of two numbers
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to calculate modular inverse of a with respect to b
int modInverse(int a, int m) {
    a = a % m;
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1)
            return x;
    }
    return -1; // This indicates failure
}

// Function to check if a number is prime
int isPrime(int n) {
    if (n <= 1) return 0;
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0)
            return 0;
    }
    return 1;
}

// Function to generate a random prime number
int generateRandomPrime(int min, int max) {
    int num;
    do {
        num = rand() % (max - min + 1) + min;
    } while (!isPrime(num));
    return num;
}

// Structure to hold the key components
typedef struct {
    int e; // public key exponent
    int d; // private key exponent
    int n; // modulus
} RSAKey;

// Function to generate RSA keys
RSAKey generateKeys() {
    int p = generateRandomPrime(61, 100); // Random prime in range
    int q = generateRandomPrime(61, 100); // Random prime in range
    RSAKey keys;
    keys.n = p * q; // n = p * q
    int phi = (p - 1) * (q - 1); // Euler's Totient

    // Choose e such that gcd(e, phi) = 1
    keys.e = 3; // commonly used value for e that is coprime with phi
    while (gcd(keys.e, phi) != 1) {
        keys.e++;
    }

    // Calculate d, the modular inverse of e
    keys.d = modInverse(keys.e, phi);

    return keys;
}

// Function to encrypt a message using RSA
int encrypt(int plaintext, RSAKey keys) {
    int encrypted = 1;
    for (int i = 0; i < keys.e; i++) {
        encrypted = (encrypted * plaintext) % keys.n;
    }
    return encrypted;
}

// Function to decrypt a message using RSA
int decrypt(int ciphertext, RSAKey keys) {
    int decrypted = 1;
    for (int i = 0; i < keys.d; i++) {
        decrypted = (decrypted * ciphertext) % keys.n;
    }
    return decrypted;
}

// Main function
int main() {
    srand(time(NULL));
    RSAKey keys = generateKeys();

    printf("Public Key: (e: %d, n: %d)\n", keys.e, keys.n);
    printf("Private Key: (d: %d, n: %d)\n", keys.d, keys.n);

    int plaintext;
    printf("Enter a plaintext integer to encrypt: ");
    scanf("%d", &plaintext);

    int ciphertext = encrypt(plaintext, keys);
    printf("Encrypted ciphertext: %d\n", ciphertext);

    int decryptedtext = decrypt(ciphertext, keys);
    printf("Decrypted plaintext: %d\n", decryptedtext);

    return 0;
}