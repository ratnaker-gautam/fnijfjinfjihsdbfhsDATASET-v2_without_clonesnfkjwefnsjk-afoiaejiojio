//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16

void generateKey(char key[KEY_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

void encrypt(char message[100], char key[KEY_SIZE]) {
    for (int i = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = (message[i] - 'A' + key[i % KEY_SIZE]) % 26 + 'A';
            } else {
                message[i] = (message[i] - 'a' + key[i % KEY_SIZE]) % 26 + 'a';
            }
        }
    }
}

void decrypt(char encryptedMessage[100], char key[KEY_SIZE]) {
    for (int i = 0; encryptedMessage[i]!= '\0'; i++) {
        if (isalpha(encryptedMessage[i])) {
            if (isupper(encryptedMessage[i])) {
                encryptedMessage[i] = (encryptedMessage[i] - key[i % KEY_SIZE] + 26) % 26 + 'A';
            } else {
                encryptedMessage[i] = (encryptedMessage[i] - key[i % KEY_SIZE] + 26) % 26 + 'a';
            }
        }
    }
}

int main() {
    char message[100];
    char key[KEY_SIZE];

    printf("Enter a message to encrypt: ");
    fgets(message, 100, stdin);

    generateKey(key);

    encrypt(message, key);

    printf("Encrypted message: %s\n", message);

    decrypt(message, key);

    printf("Decrypted message: %s\n", message);

    return 0;
}