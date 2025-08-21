//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 1000
#define BASE 65537

// Function to generate random prime number
int isPrime(int n) {
    int i;
    for (i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to find GCD of two numbers
int gcd(int a, int b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

// Function to calculate modular exponentiation
int power(int base, int exponent, int modulus) {
    int result = 1;
    while (exponent > 0) {
        if (exponent % 2 == 1) {
            result = (result * base) % modulus;
        }
        base = (base * base) % modulus;
        exponent /= 2;
    }
    return result;
}

// Function to generate public and private keys
void generateKeys(int *publicKey, int *privateKey) {
    int i;
    int p, q;

    // Generate two random prime numbers
    do {
        p = rand() % MAX_SIZE + 2;
        q = rand() % MAX_SIZE + 2;
    } while (!isPrime(p) ||!isPrime(q));

    // Calculate n = p * q and phi = (p - 1) * (q - 1)
    *publicKey = p * q;
    *privateKey = (p - 1) * (q - 1);

    // Calculate e such that e is coprime to phi
    i = 2;
    while (gcd(i, *privateKey)!= 1) {
        i++;
    }
    *publicKey = i;
}

// Function to encrypt message using public key
void encrypt(int message, int publicKey, int *encryptedMessage) {
    *encryptedMessage = power(message, publicKey, BASE);
}

// Function to decrypt message using private key
void decrypt(int encryptedMessage, int privateKey, int *message) {
    *message = power(encryptedMessage, privateKey, BASE);
}

int main() {
    int publicKey, privateKey, message, encryptedMessage, decryptedMessage;

    // Generate public and private keys
    generateKeys(&publicKey, &privateKey);

    // Encrypt message
    message = 123;
    encryptedMessage = 0;
    encrypt(message, publicKey, &encryptedMessage);

    // Decrypt message
    decrypt(encryptedMessage, privateKey, &decryptedMessage);

    // Print results
    printf("Public Key: %d\n", publicKey);
    printf("Private Key: %d\n", privateKey);
    printf("Message: %d\n", message);
    printf("Encrypted Message: %d\n", encryptedMessage);
    printf("Decrypted Message: %d\n", decryptedMessage);

    return 0;
}