//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100
#define PRIME 101
#define BASE 3

// Function to generate random prime number
int isPrime(int num) {
    int i;
    if (num <= 1)
        return 0;
    for (i = 2; i <= num / 2; i++) {
        if (num % i == 0)
            return 0;
    }
    return 1;
}

// Function to generate public and private keys
void generateKeys(int *publicKey, int *privateKey) {
    int i, j;
    for (i = 0; i < MAX; i++) {
        publicKey[i] = BASE + rand() % (PRIME - BASE);
    }
    for (i = 0; i < MAX; i++) {
        do {
            j = rand() % MAX;
        } while (publicKey[j] == i + BASE);
        privateKey[i] = publicKey[j];
    }
}

// Function to encrypt message using public key
void encrypt(int *message, int *publicKey, int *encryptedMessage) {
    int i;
    for (i = 0; i < MAX; i++) {
        encryptedMessage[i] = (message[i] + publicKey[i]) % PRIME;
    }
}

// Function to decrypt message using private key
void decrypt(int *encryptedMessage, int *privateKey, int *decryptedMessage) {
    int i;
    for (i = 0; i < MAX; i++) {
        decryptedMessage[i] = (encryptedMessage[i] - privateKey[i]) % PRIME;
        if (decryptedMessage[i] < 0)
            decryptedMessage[i] += PRIME;
    }
}

int main() {
    int publicKey[MAX], privateKey[MAX], message[MAX], encryptedMessage[MAX], decryptedMessage[MAX];
    int i;

    // Generate public and private keys
    generateKeys(publicKey, privateKey);

    // Encrypt message using public key
    printf("Enter message to encrypt: ");
    for (i = 0; i < MAX; i++) {
        scanf("%d", &message[i]);
    }
    encrypt(message, publicKey, encryptedMessage);

    // Decrypt message using private key
    decrypt(encryptedMessage, privateKey, decryptedMessage);

    // Print decrypted message
    printf("Decrypted message: ");
    for (i = 0; i < MAX; i++) {
        printf("%d ", decryptedMessage[i]);
    }

    return 0;
}