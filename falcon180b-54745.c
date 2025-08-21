//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1024

// Function to generate a random prime number
int isPrime(int n) {
    int i;
    for(i=2;i<=sqrt(n);i++) {
        if(n%i==0) {
            return 0;
        }
    }
    return 1;
}

// Function to generate random keys
void generateKeys(int *publicKey, int *privateKey) {
    int i;
    for(i=0;i<MAX_SIZE;i++) {
        *publicKey = rand() % MAX_SIZE;
        *privateKey = rand() % MAX_SIZE;
        while(!isPrime(*publicKey)) {
            *publicKey = rand() % MAX_SIZE;
        }
        while(!isPrime(*privateKey)) {
            *privateKey = rand() % MAX_SIZE;
        }
    }
}

// Function to encrypt the message
void encrypt(int publicKey, char *message, char *encryptedMessage) {
    int i,j;
    for(i=0;i<strlen(message);i++) {
        encryptedMessage[i] = message[i] ^ publicKey;
    }
}

// Function to decrypt the message
void decrypt(int privateKey, char *encryptedMessage, char *decryptedMessage) {
    int i;
    for(i=0;i<strlen(encryptedMessage);i++) {
        decryptedMessage[i] = encryptedMessage[i] ^ privateKey;
    }
}

int main() {
    int publicKey, privateKey;
    char message[MAX_SIZE], encryptedMessage[MAX_SIZE], decryptedMessage[MAX_SIZE];
    generateKeys(&publicKey, &privateKey);
    printf("Public Key: %d\n", publicKey);
    printf("Private Key: %d\n", privateKey);
    printf("Enter the message to be encrypted:\n");
    scanf("%s", message);
    encrypt(publicKey, message, encryptedMessage);
    printf("Encrypted Message: %s\n", encryptedMessage);
    decrypt(privateKey, encryptedMessage, decryptedMessage);
    printf("Decrypted Message: %s\n", decryptedMessage);
    return 0;
}