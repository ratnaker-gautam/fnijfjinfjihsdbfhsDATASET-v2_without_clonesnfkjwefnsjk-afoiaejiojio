//Falcon-180B DATASET v1.0 Category: Encryption ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

void generate_key(char* key) {
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

void encrypt(char* plaintext, char* key, char* ciphertext) {
    int plaintext_length = strlen(plaintext);
    int ciphertext_length = plaintext_length + 1;
    ciphertext[ciphertext_length - 1] = '\0';

    for (int i = 0; i < plaintext_length; i += BLOCK_SIZE) {
        char block[BLOCK_SIZE + 1];
        strncpy(block, plaintext + i, BLOCK_SIZE);
        block[BLOCK_SIZE] = '\0';

        for (int j = 0; j < BLOCK_SIZE; j++) {
            block[j] = block[j] + key[j % KEY_LENGTH];
        }

        strcat(ciphertext, block);
    }
}

void decrypt(char* ciphertext, char* key, char* plaintext) {
    int ciphertext_length = strlen(ciphertext);
    int plaintext_length = ciphertext_length - 1;

    for (int i = 0; i < ciphertext_length; i += BLOCK_SIZE) {
        char block[BLOCK_SIZE + 1];
        strncpy(block, ciphertext + i, BLOCK_SIZE);
        block[BLOCK_SIZE] = '\0';

        for (int j = 0; j < BLOCK_SIZE; j++) {
            block[j] = block[j] - key[j % KEY_LENGTH];
        }

        strcat(plaintext, block);
    }
}

int main() {
    char plaintext[1000];
    char key[KEY_LENGTH];
    char ciphertext[1000];

    printf("Enter plaintext: ");
    fgets(plaintext, 1000, stdin);

    generate_key(key);

    encrypt(plaintext, key, ciphertext);

    printf("Ciphertext: %s\n", ciphertext);

    decrypt(ciphertext, key, plaintext);

    printf("Decrypted plaintext: %s\n", plaintext);

    return 0;
}