//Falcon-180B DATASET v1.0 Category: Encryption ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(char *key, int size) {
    int i;
    for (i = 0; i < size; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(char *message, char *key, int size) {
    int i, j, k;
    char block[BLOCK_SIZE];

    for (i = 0; i < strlen(message); i += BLOCK_SIZE) {
        strncpy(block, message + i, BLOCK_SIZE);

        for (j = 0; j < BLOCK_SIZE; j++) {
            block[j] ^= key[j % size];
        }

        for (k = 0; k < BLOCK_SIZE; k++) {
            message[i + k] = block[k];
        }
    }
}

void decrypt(char *message, char *key, int size) {
    int i, j, k;
    char block[BLOCK_SIZE];

    for (i = 0; i < strlen(message); i += BLOCK_SIZE) {
        strncpy(block, message + i, BLOCK_SIZE);

        for (j = 0; j < BLOCK_SIZE; j++) {
            block[j] ^= key[j % size];
        }

        for (k = 0; k < BLOCK_SIZE; k++) {
            message[i + k] = block[k];
        }
    }
}

int main() {
    char message[] = "This is a secret message";
    char key[KEY_SIZE];

    generate_key(key, KEY_SIZE);

    printf("Original message: %s\n", message);

    encrypt(message, key, KEY_SIZE);
    printf("Encrypted message: %s\n", message);

    decrypt(message, key, KEY_SIZE);
    printf("Decrypted message: %s\n", message);

    return 0;
}