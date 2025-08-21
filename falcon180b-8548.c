//Falcon-180B DATASET v1.0 Category: Encryption ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(char *key) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[KEY_SIZE] = '\0';
}

void encrypt(char *plaintext, char *key) {
    int i, j;
    char block[BLOCK_SIZE];
    char ciphertext[strlen(plaintext)];

    for (i = 0; i < strlen(plaintext); i += BLOCK_SIZE) {
        memset(block, 0, BLOCK_SIZE);
        strncat(block, plaintext + i, BLOCK_SIZE);

        for (j = 0; j < BLOCK_SIZE; j++) {
            if (isalpha(block[j])) {
                block[j] = (tolower(block[j]) - 'a' + (int)key[j % KEY_SIZE]) % 26 + 'a';
            }
        }

        strncat(ciphertext, block, BLOCK_SIZE);
    }

    strcpy(plaintext, ciphertext);
}

void decrypt(char *ciphertext, char *key) {
    int i, j;
    char block[BLOCK_SIZE];
    char plaintext[strlen(ciphertext)];

    for (i = 0; i < strlen(ciphertext); i += BLOCK_SIZE) {
        memset(block, 0, BLOCK_SIZE);
        strncat(block, ciphertext + i, BLOCK_SIZE);

        for (j = 0; j < BLOCK_SIZE; j++) {
            if (isalpha(block[j])) {
                block[j] = (tolower(block[j]) - (int)key[j % KEY_SIZE] + 26) % 26 + 'a';
            }
        }

        strncat(plaintext, block, BLOCK_SIZE);
    }

    strcpy(ciphertext, plaintext);
}

int main() {
    char plaintext[1000];
    char ciphertext[1000];
    char key[KEY_SIZE + 1];

    printf("Enter a plaintext message: ");
    fgets(plaintext, sizeof(plaintext), stdin);

    generate_key(key);

    encrypt(plaintext, key);
    printf("Encrypted message: %s\n", ciphertext);

    decrypt(ciphertext, key);
    printf("Decrypted message: %s\n", plaintext);

    return 0;
}