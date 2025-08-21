//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(char* key) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    int i;

    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = charset[rand() % strlen(charset)];
    }
}

void encrypt(char* plaintext, char* key, char* ciphertext) {
    int i, j;
    char block[BLOCK_SIZE + 1] = {0};

    for (i = 0; i < strlen(plaintext); i += BLOCK_SIZE) {
        strncat(block, plaintext + i, BLOCK_SIZE);

        for (j = 0; j < BLOCK_SIZE; j++) {
            block[j] = block[j] ^ key[j % KEY_SIZE];
        }

        strncat(ciphertext, block, BLOCK_SIZE);
    }
}

void decrypt(char* ciphertext, char* key, char* plaintext) {
    int i, j;
    char block[BLOCK_SIZE + 1] = {0};

    for (i = 0; i < strlen(ciphertext); i += BLOCK_SIZE) {
        strncat(block, ciphertext + i, BLOCK_SIZE);

        for (j = 0; j < BLOCK_SIZE; j++) {
            block[j] = block[j] ^ key[j % KEY_SIZE];
        }

        strncat(plaintext, block, BLOCK_SIZE);
    }
}

int main() {
    char plaintext[1000] = "Hello, world! ";
    char ciphertext[1000] = {0};
    char key[KEY_SIZE] = {0};

    generate_key(key);

    printf("Plaintext: %s\n", plaintext);
    printf("Key: %s\n", key);

    encrypt(plaintext, key, ciphertext);

    printf("Ciphertext: %s\n", ciphertext);

    decrypt(ciphertext, key, plaintext);

    printf("Decrypted plaintext: %s\n", plaintext);

    return 0;
}