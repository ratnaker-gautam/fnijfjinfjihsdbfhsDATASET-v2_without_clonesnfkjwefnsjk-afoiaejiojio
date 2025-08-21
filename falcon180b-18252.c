//Falcon-180B DATASET v1.0 Category: Encryption ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define KEY "mysecretkey"
#define BLOCK_SIZE 8

void encrypt(char* plaintext, char* ciphertext, int length) {
    char key[strlen(KEY)];
    strcpy(key, KEY);
    int i, j;

    for (i = 0, j = 0; i < length; i += BLOCK_SIZE, j += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        strncpy(block, plaintext + i, BLOCK_SIZE);
        block[BLOCK_SIZE - 1] = '\0';

        int xor_result = 0;
        for (int k = 0; k < strlen(block); k++) {
            xor_result ^= block[k] ^ key[k % strlen(key)];
        }

        strncpy(ciphertext + j, &xor_result, BLOCK_SIZE);
    }
}

void decrypt(char* ciphertext, char* plaintext, int length) {
    char key[strlen(KEY)];
    strcpy(key, KEY);
    int i, j;

    for (i = 0, j = 0; i < length; i += BLOCK_SIZE, j += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        strncpy(block, ciphertext + i, BLOCK_SIZE);
        block[BLOCK_SIZE - 1] = '\0';

        int xor_result = 0;
        for (int k = 0; k < strlen(block); k++) {
            xor_result ^= block[k] ^ key[k % strlen(key)];
        }

        strncpy(plaintext + j, &xor_result, BLOCK_SIZE);
    }
}

int main() {
    char plaintext[] = "Hello, world!";
    char ciphertext[strlen(plaintext)];
    char decrypted_text[strlen(plaintext)];

    int plaintext_length = strlen(plaintext);
    int ciphertext_length = strlen(ciphertext);

    encrypt(plaintext, ciphertext, plaintext_length);
    printf("Encrypted text: %s\n", ciphertext);

    decrypt(ciphertext, decrypted_text, ciphertext_length);
    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}