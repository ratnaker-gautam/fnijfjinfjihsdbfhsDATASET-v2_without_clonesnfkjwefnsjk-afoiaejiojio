//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 256
#define KEY_SIZE 16

void generateKey(char *key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(char *message, char *key) {
    for (int i = 0; i < strlen(message); i++) {
        message[i] = message[i] ^ key[i % KEY_SIZE];
    }
}

void decrypt(char *message, char *key) {
    for (int i = 0; i < strlen(message); i++) {
        message[i] = message[i] ^ key[i % KEY_SIZE];
    }
}

int main() {
    char message[SIZE];
    char key[KEY_SIZE];
    char encryptedMessage[SIZE];
    char decryptedMessage[SIZE];

    printf("Enter a message to encrypt: ");
    fgets(message, SIZE, stdin);

    generateKey(key);

    printf("Encryption key: ");
    for (int i = 0; i < KEY_SIZE; i++) {
        printf("%d ", key[i]);
    }

    encrypt(message, key);

    printf("Encrypted message: ");
    for (int i = 0; i < strlen(encryptedMessage); i++) {
        printf("%d ", encryptedMessage[i]);
    }

    decrypt(encryptedMessage, key);

    printf("Decrypted message: ");
    for (int i = 0; i < strlen(decryptedMessage); i++) {
        printf("%c", decryptedMessage[i]);
    }

    return 0;
}