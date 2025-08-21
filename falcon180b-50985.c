//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1024

typedef struct {
    int prime;
    int base;
    int publicKey[MAX_SIZE];
    int privateKey[MAX_SIZE];
} KeyPair;

KeyPair generateKeys() {
    KeyPair keys;
    srand(time(NULL));
    keys.prime = rand() % 1000 + 1;
    keys.base = rand() % keys.prime;
    for (int i = 0; i < MAX_SIZE; i++) {
        keys.publicKey[i] = rand() % keys.prime;
        keys.privateKey[i] = rand() % keys.prime;
    }
    return keys;
}

void encrypt(int message[], int key[], int n) {
    for (int i = 0; i < n; i++) {
        message[i] = (message[i] * key[i]) % 1000;
    }
}

void decrypt(int message[], int key[], int n) {
    for (int i = 0; i < n; i++) {
        message[i] = (message[i] * (1000 - key[i])) % 1000;
    }
}

void printArray(int array[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    KeyPair keys = generateKeys();
    int message[MAX_SIZE];
    printf("Enter message to encrypt: ");
    for (int i = 0; i < MAX_SIZE && scanf("%d", &message[i])!= EOF; i++) {
        if (i == MAX_SIZE - 1) {
            printf("Message is too long.\n");
            return 0;
        }
    }

    encrypt(message, keys.publicKey, MAX_SIZE);

    printf("Encrypted message: ");
    printArray(message, MAX_SIZE);

    decrypt(message, keys.privateKey, MAX_SIZE);

    printf("Decrypted message: ");
    printArray(message, MAX_SIZE);

    return 0;
}