//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} CipherText;

void generateKey(char key[], int length) {
    for (int i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[length] = '\0';
}

void encrypt(char message[], char key[]) {
    int messageLength = strlen(message);
    int keyLength = strlen(key);

    for (int i = 0; i < messageLength; i++) {
        if (isalpha(message[i])) {
            message[i] = (message[i] - 'A' + key[i % keyLength] - 'A') % 26 + 'A';
        }
    }
}

void decrypt(char message[], char key[]) {
    int messageLength = strlen(message);
    int keyLength = strlen(key);

    for (int i = 0; i < messageLength; i++) {
        if (isalpha(message[i])) {
            message[i] = (message[i] - 'A' - key[i % keyLength] - 'A' + 26) % 26 + 'A';
        }
    }
}

int main() {
    CipherText cipherText;
    generateKey(cipherText.key, MAX_KEY_LENGTH);

    printf("Enter a message to encrypt: ");
    scanf("%s", cipherText.message);

    encrypt(cipherText.message, cipherText.key);
    printf("Encrypted message: %s\n", cipherText.message);

    decrypt(cipherText.message, cipherText.key);
    printf("Decrypted message: %s\n", cipherText.message);

    return 0;
}