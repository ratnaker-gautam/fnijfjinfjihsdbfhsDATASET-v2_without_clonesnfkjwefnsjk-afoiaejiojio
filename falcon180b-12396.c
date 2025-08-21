//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

void encrypt(char *key, char *message) {
    int i, j;
    char *buffer = malloc(strlen(message) + 1);
    strcpy(buffer, message);

    for (i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            message[i] = toupper(message[i]);
        }
    }

    for (i = 0; i < strlen(message); i += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        memset(block, 0, BLOCK_SIZE);
        memcpy(block, message + i, BLOCK_SIZE > strlen(message) - i? strlen(message) - i : BLOCK_SIZE);

        for (j = 0; j < strlen(block); j++) {
            int index = (int)block[j] - 65;
            message[i + j] = (index + (int)key[j % KEY_LENGTH]) % 26 + 65;
        }
    }

    printf("Encrypted message: %s\n", message);
}

void decrypt(char *key, char *message) {
    int i, j;
    char *buffer = malloc(strlen(message) + 1);
    strcpy(buffer, message);

    for (i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            message[i] = toupper(message[i]);
        }
    }

    for (i = 0; i < strlen(message); i += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        memset(block, 0, BLOCK_SIZE);
        memcpy(block, message + i, BLOCK_SIZE > strlen(message) - i? strlen(message) - i : BLOCK_SIZE);

        for (j = 0; j < strlen(block); j++) {
            int index = (int)block[j] - 65;
            message[i + j] = (index - (int)key[j % KEY_LENGTH] + 26) % 26 + 65;
        }
    }

    printf("Decrypted message: %s\n", message);
}

int main() {
    char *key = "secret_key_12345";
    char *message = "This is a secret message";

    encrypt(key, message);
    decrypt(key, message);

    free(message);
    return 0;
}