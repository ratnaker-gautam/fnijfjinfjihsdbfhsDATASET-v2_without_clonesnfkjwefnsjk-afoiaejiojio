//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8
#define ROUNDS 10

void generate_key(char* key) {
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(char* message, char* key, char* encrypted_message) {
    for (int i = 0; i < strlen(message); i += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        strncpy(block, message + i, BLOCK_SIZE);
        for (int j = 0; j < BLOCK_SIZE; j++) {
            block[j] ^= key[j];
        }
        strcat(encrypted_message, block);
    }
}

void decrypt(char* encrypted_message, char* key, char* message) {
    for (int i = 0; i < strlen(encrypted_message); i += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        strncpy(block, encrypted_message + i, BLOCK_SIZE);
        for (int j = 0; j < BLOCK_SIZE; j++) {
            block[j] ^= key[j];
        }
        strcat(message, block);
    }
}

int main() {
    char message[] = "This is a secret message!";
    char encrypted_message[strlen(message)];
    char key[KEY_LENGTH];

    generate_key(key);

    printf("Original message: %s\n", message);

    encrypt(message, key, encrypted_message);
    printf("Encrypted message: %s\n", encrypted_message);

    decrypt(encrypted_message, key, message);
    printf("Decrypted message: %s\n", message);

    return 0;
}