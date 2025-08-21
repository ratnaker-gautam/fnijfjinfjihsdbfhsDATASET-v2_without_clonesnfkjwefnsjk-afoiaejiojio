//Falcon2-11B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to generate a random prime number
int generatePrime(int n) {
    int i, j, k, l;
    int p = 0;
    for (i = 0; i < n; i++) {
        p += (rand() % 10);
    }
    for (j = 0; j < (n / 2); j++) {
        k = (rand() % (p - 1)) + 1;
        for (l = 0; l < (n / 2); l++) {
            if (k == (p - 1)) {
                p = 0;
                break;
            }
            k = (k * p) % (p - 1);
        }
        if (k == 1) {
            p = 0;
            break;
        }
    }
    return p;
}

// Function to calculate the modulo of a number
int modulo(int a, int b) {
    return ((a % b) + b) % b;
}

// Function to calculate the modular exponentiation of a number
int modExp(int base, int exp, int mod) {
    int result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = modulo(result * base, mod);
        }
        base = modulo(base * base, mod);
        exp /= 2;
    }
    return result;
}

// Function to encrypt a message using RSA
void encrypt(char *message, int *publicKey) {
    int i, j, k, l, m, n, p, q, s, t;
    int plainText = 0;
    int encryptedText = 0;

    // Generate two random prime numbers
    q = generatePrime(50);
    p = generatePrime(50);

    // Calculate the modulus and the multiplicative inverse of 1 mod p
    for (i = 2; i <= p; i++) {
        if (p % i == 0) {
            q = i;
            break;
        }
    }
    s = modExp(p - 1, q - 1, p);

    // Calculate the public key
    n = p * q;
    publicKey[0] = p;
    publicKey[1] = q;

    // Encrypt the message
    for (i = 0; message[i]!= '\0'; i++) {
        plainText = (plainText * 10 + (message[i] - '0')) % p;
        encryptedText = modulo(encryptedText * publicKey[0] + plainText, n);
    }

    // Print the encrypted message
    printf("Encrypted message: %d\n", encryptedText);
}

// Function to decrypt an encrypted message using RSA
void decrypt(int *privateKey, char *message) {
    int i, j, k, l, m, n, p, q, s, t;
    int encryptedText = 0;
    int plainText = 0;

    // Calculate the private key
    p = privateKey[0];
    q = privateKey[1];
    s = modExp(p - 1, q - 1, p);

    // Decrypt the message
    for (i = 0; message[i]!= '\0'; i++) {
        encryptedText = modulo(encryptedText * privateKey[1] + (message[i] - '0'), p);
        plainText = modulo(plainText * s + encryptedText, p);
    }

    // Print the decrypted message
    printf("Decrypted message: %d\n", plainText);
}

// Main function
int main() {
    int publicKey[2];
    int privateKey[2];
    char message[100];
    char decryptedMessage[100];

    // Generate random prime numbers for public and private keys
    privateKey[0] = generatePrime(50);
    privateKey[1] = generatePrime(50);
    publicKey[0] = generatePrime(50);
    publicKey[1] = generatePrime(50);

    // Get the message to be encrypted
    printf("Enter the message to be encrypted: ");
    scanf("%s", message);

    // Encrypt the message
    encrypt(message, publicKey);

    // Get the encrypted message to be decrypted
    printf("Enter the encrypted message to be decrypted: ");
    scanf("%s", message);

    // Decrypt the encrypted message
    decrypt(privateKey, message);

    // Print the decrypted message
    printf("Decrypted message: %s\n", decryptedMessage);

    return 0;
}