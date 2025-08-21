//Falcon-180B DATASET v1.0 Category: Encryption ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

void generate_key(char *key) {
    int i;
    for (i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[KEY_LENGTH] = '\0';
}

void encrypt(char *message, char *key, char *ciphertext) {
    int i, j;
    char block[BLOCK_SIZE];
    for (i = 0; i < strlen(message); i += BLOCK_SIZE) {
        strncpy(block, message + i, BLOCK_SIZE);
        block[BLOCK_SIZE - 1] = '\0';
        for (j = 0; j < BLOCK_SIZE; j++) {
            if (isalpha(block[j])) {
                ciphertext[i + j] = block[j] ^ key[j % KEY_LENGTH];
            } else {
                ciphertext[i + j] = block[j];
            }
        }
    }
    ciphertext[strlen(message)] = '\0';
}

void decrypt(char *ciphertext, char *key, char *message) {
    int i, j;
    char block[BLOCK_SIZE];
    for (i = 0; i < strlen(ciphertext); i += BLOCK_SIZE) {
        strncpy(block, ciphertext + i, BLOCK_SIZE);
        block[BLOCK_SIZE - 1] = '\0';
        for (j = 0; j < BLOCK_SIZE; j++) {
            if (isalpha(block[j])) {
                message[i + j] = block[j] ^ key[j % KEY_LENGTH];
            } else {
                message[i + j] = block[j];
            }
        }
    }
    message[strlen(ciphertext)] = '\0';
}

int main() {
    char message[1000], key[KEY_LENGTH + 1], ciphertext[1000];
    generate_key(key);
    printf("Enter message to encrypt: ");
    scanf("%s", message);
    encrypt(message, key, ciphertext);
    printf("Encrypted message: %s\n", ciphertext);
    decrypt(ciphertext, key, message);
    printf("Decrypted message: %s\n", message);
    return 0;
}