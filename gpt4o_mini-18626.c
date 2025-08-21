//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// A simple function to calculate the greatest common divisor
int gcd(int a, int b) {
    return (b == 0) ? a : gcd(b, a % b);
}

// A simple function to find modular multiplicative inverse
int modInverse(int a, int m) {
    a = a % m;
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return -1; // If no inverse exists
}

// Power function to compute (x^y) % p
int power(int x, unsigned int y, int p) {
    int res = 1;
    x = x % p;
    while (y > 0) {
        if (y & 1)
            res = (res * x) % p;
        y = y >> 1;
        x = (x * x) % p;
    }
    return res;
}

// Function to generate keys
void generateKeys(int *publicKey, int *privateKey) {
    int p = 61; // A prime number
    int q = 53; // Another prime number
    int n = p * q; // n = pq
    int phi = (p - 1) * (q - 1); // phi(n)

    // Choose e
    int e;
    for (e = 2; e < phi; e++) {
        if (gcd(e, phi) == 1)
            break;
    }

    // Calculate d
    int d = modInverse(e, phi);

    // Setting up the keys
    *publicKey = e;
    *privateKey = d;

    printf("Love Keys Generated!\n");
    printf("Public Key (e, n): (%d, %d)\n", *publicKey, n);
    printf("Private Key (d, n): (%d, %d)\n\n", *privateKey, n);
}

// Function to encrypt with public key
int encrypt(int plainText, int publicKey, int n) {
    return power(plainText, publicKey, n);
}

// Function to decrypt with private key
int decrypt(int cipherText, int privateKey, int n) {
    return power(cipherText, privateKey, n);
}

// Function to send a love letter
void sendLoveLetter(int message) {
    printf("Sending a romantic message: %d\n", message);
}

// Function to decipher love letter
void readLoveLetter(int cipherText, int decryptedMessage) {
    printf("Receiving the romantic message: %d\n", decryptedMessage);
}

int main() {
    srand(time(NULL)); // Seed for randomization

    // Alice and Bob's keys
    int alicePublicKey, alicePrivateKey;
    generateKeys(&alicePublicKey, &alicePrivateKey);

    int bobPublicKey, bobPrivateKey;
    generateKeys(&bobPublicKey, &bobPrivateKey);

    // A love letter transformed into a simple integer
    int loveMessage = 42; // The essence of their love
    printf("Alice writes: The essence of our love is represented by: %d\n", loveMessage);

    // Encrypting the love message with Bob's public key
    int cipherText = encrypt(loveMessage, bobPublicKey, bobPublicKey * bobPrivateKey);
    sendLoveLetter(cipherText);

    // Bob receives and decrypts the message
    int decryptedMessage = decrypt(cipherText, bobPrivateKey, bobPublicKey * bobPrivateKey);
    readLoveLetter(cipherText, decryptedMessage);

    // Ending the beautiful tale
    printf("Dear Alice,\n");
    printf("After all the twists of fate, our hearts remain entwined with love.\n");
    printf("Together, we decipher life's sonnets written in the stars.\n\n");

    return 0;
}