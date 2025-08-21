//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

// Function to generate random prime numbers
int isPrime(int n) {
    if (n <= 1) {
        return 0;
    }
    for (int i = 2; i <= n / 2; i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to calculate gcd of two numbers using Euclidean algorithm
int gcd(int a, int b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

// Function to generate public and private keys
void generateKeys(int *publicKey, int *privateKey) {
    int p, q, n, phi;
    do {
        p = rand() % MAX_SIZE + 1;
        q = rand() % MAX_SIZE + 1;
    } while (!isPrime(p) ||!isPrime(q));

    n = p * q;
    phi = (p - 1) * (q - 1);

    *publicKey = n;
    *privateKey = phi;
}

// Function to encrypt message using public key
void encrypt(int message, int publicKey, int *encryptedMessage) {
    int e = 65537; // Arbitrary value for encryption key
    int m = message % publicKey;
    int c = (int)pow(m, e) % publicKey;
    *encryptedMessage = c;
}

// Function to decrypt message using private key
void decrypt(int encryptedMessage, int privateKey, int *decryptedMessage) {
    int d = gcd(65537, privateKey); // Calculate modular inverse of e
    int m = (int)pow(encryptedMessage, d) % privateKey;
    *decryptedMessage = m;
}

int main() {
    int publicKey, privateKey, message, encryptedMessage, decryptedMessage;
    srand(time(NULL));
    generateKeys(&publicKey, &privateKey);
    printf("Public key: %d\n", publicKey);
    printf("Private key: %d\n", privateKey);

    message = 123;
    encrypt(message, publicKey, &encryptedMessage);
    printf("Encrypted message: %d\n", encryptedMessage);

    decrypt(encryptedMessage, privateKey, &decryptedMessage);
    printf("Decrypted message: %d\n", decryptedMessage);

    return 0;
}