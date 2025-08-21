//Falcon-180B DATASET v1.0 Category: Encryption ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

void encrypt(char* plaintext, char* key, char* ciphertext) {
    int i, j, k;
    char block[BLOCK_SIZE];
    char state[16];
    char s[16];
    for (i = 0; i < strlen(plaintext); i += BLOCK_SIZE) {
        memset(state, 0, sizeof(state));
        for (j = 0; j < BLOCK_SIZE && i + j < strlen(plaintext); j++) {
            state[(j + 1) % 16] ^= plaintext[i + j];
        }
        for (j = 0; j < 16; j++) {
            s[j] = state[j] ^ key[j];
        }
        for (j = 0; j < BLOCK_SIZE; j++) {
            block[j] = plaintext[i + j];
            block[j] ^= s[j % 16];
        }
        strncat(ciphertext, block, BLOCK_SIZE);
    }
}

void decrypt(char* ciphertext, char* key, char* plaintext) {
    int i, j, k;
    char block[BLOCK_SIZE];
    char state[16];
    char s[16];
    for (i = 0; i < strlen(ciphertext); i += BLOCK_SIZE) {
        memset(state, 0, sizeof(state));
        for (j = 0; j < BLOCK_SIZE && i + j < strlen(ciphertext); j++) {
            state[(j + 1) % 16] ^= ciphertext[i + j];
        }
        for (j = 0; j < 16; j++) {
            s[j] = state[j] ^ key[j];
        }
        for (j = 0; j < BLOCK_SIZE; j++) {
            block[j] = ciphertext[i + j];
            block[j] ^= s[j % 16];
        }
        strncat(plaintext, block, BLOCK_SIZE);
    }
}

int main() {
    char plaintext[100] = "The quick brown fox jumps over the lazy dog. ";
    char key[KEY_LENGTH] = "secret_key_123";
    char ciphertext[100];
    char decrypted_text[100];
    encrypt(plaintext, key, ciphertext);
    printf("Original Text: %s\n", plaintext);
    printf("Encrypted Text: %s\n", ciphertext);
    decrypt(ciphertext, key, decrypted_text);
    printf("Decrypted Text: %s\n", decrypted_text);
    return 0;
}