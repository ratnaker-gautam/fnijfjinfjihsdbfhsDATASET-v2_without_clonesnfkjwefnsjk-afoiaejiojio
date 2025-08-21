//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

// Function to generate prime numbers
int isPrime(int num) {
    int i;
    for(i = 2; i <= num/2; i++) {
        if(num % i == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to generate public and private keys
void generateKeys(int *publicKey, int *privateKey) {
    int i;
    for(i = 0; i < 2; i++) {
        *publicKey = rand() % MAX_SIZE;
        while(!isPrime(*publicKey)) {
            *publicKey = rand() % MAX_SIZE;
        }
        *privateKey = rand() % MAX_SIZE;
        while(!isPrime(*privateKey)) {
            *privateKey = rand() % MAX_SIZE;
        }
    }
}

// Function to encrypt message
void encryptMessage(int publicKey, char *message, char *encryptedMessage) {
    int i, j;
    for(i = 0, j = 0; message[i]; i++) {
        encryptedMessage[j] = message[i] ^ publicKey;
        j++;
        if(j == MAX_SIZE) {
            break;
        }
    }
    encryptedMessage[j] = '\0';
}

// Function to decrypt message
void decryptMessage(int privateKey, char *encryptedMessage, char *decryptedMessage) {
    int i, j;
    for(i = 0, j = 0; encryptedMessage[i]; i++) {
        decryptedMessage[j] = encryptedMessage[i] ^ privateKey;
        j++;
        if(j == MAX_SIZE) {
            break;
        }
    }
    decryptedMessage[j] = '\0';
}

// Main function
int main() {
    int publicKey, privateKey;
    char message[MAX_SIZE], encryptedMessage[MAX_SIZE], decryptedMessage[MAX_SIZE];

    // Generate public and private keys
    generateKeys(&publicKey, &privateKey);

    // Encrypt message
    strcpy(message, "Hello, World!");
    encryptMessage(publicKey, message, encryptedMessage);

    // Decrypt message
    decryptMessage(privateKey, encryptedMessage, decryptedMessage);

    // Print results
    printf("Public Key: %d\n", publicKey);
    printf("Private Key: %d\n", privateKey);
    printf("Encrypted Message: %s\n", encryptedMessage);
    printf("Decrypted Message: %s\n", decryptedMessage);

    return 0;
}