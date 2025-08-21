//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to compute GCD of two numbers
int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Function to find modular multiplicative inverse of a under modulo m
int modInverse(int a, int m) {
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return -1; // Not found
}

// Function to calculate (base^exp) % mod
long long power(long long base, long long exp, long long mod) {
    long long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

// Function to generate public and private keys
void generateKeys(int *publicKey, int *privateKey, int *n) {
    // Choose two primes;
    int p = 61; // 1st noble prime
    int q = 53; // 2nd noble prime

    // Calculate n
    *n = p * q;

    // Calculate Euler's Totient
    int phi = (p - 1) * (q - 1);

    // Choose e that is coprime to phi
    int e = 3;
    while (gcd(e, phi) != 1) { e++; }

    // Calculate d
    *privateKey = modInverse(e, phi);
    *publicKey = e;

    printf("Royal keys forged! Public Key: %d, Private Key: %d, n: %d\n", *publicKey, *privateKey, *n);
}

// Function to encrypt a message
long long encrypt(long long message, int publicKey, int n) {
    return power(message, publicKey, n);
}

// Function to decrypt a message
long long decrypt(long long cipherText, int privateKey, int n) {
    return power(cipherText, privateKey, n);
}

// Main function
int main() {
    int publicKey, privateKey, n;
    
    // Creating noble keys
    generateKeys(&publicKey, &privateKey, &n);

    // Message from the kingdom
    long long message;
    printf("Enter the message (as a number) to be sent to the noble knights: ");
    scanf("%lld", &message);

    // Encrypting the message
    long long cipherText = encrypt(message, publicKey, n);
    printf("The knight's encrypted message to the kingdom is: %lld\n", cipherText);

    // Decrypting the message
    long long decryptedMessage = decrypt(cipherText, privateKey, n);
    printf("The faithful knight decrypted the message: %lld\n", decryptedMessage);

    return 0;
}