//Falcon-180B DATASET v1.0 Category: Encryption ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

void encrypt(char* plaintext, char* key, char* ciphertext) {
    int i, j, k;
    char block[BLOCK_SIZE];
    memset(ciphertext, 0, strlen(plaintext));
    for (i = 0; i < strlen(plaintext); i += BLOCK_SIZE) {
        for (j = 0; j < BLOCK_SIZE && i + j < strlen(plaintext); j++) {
            block[j] = tolower(plaintext[i + j]);
        }
        for (k = 0; k < BLOCK_SIZE; k++) {
            if (isalpha(block[k])) {
                ciphertext[i + k] = (block[k] + key[k % KEY_LENGTH]) % 26 + 'a';
            } else {
                ciphertext[i + k] = block[k];
            }
        }
    }
}

void decrypt(char* ciphertext, char* key, char* plaintext) {
    int i, j, k;
    char block[BLOCK_SIZE];
    memset(plaintext, 0, strlen(ciphertext));
    for (i = 0; i < strlen(ciphertext); i += BLOCK_SIZE) {
        for (j = 0; j < BLOCK_SIZE && i + j < strlen(ciphertext); j++) {
            block[j] = ciphertext[i + j];
        }
        for (k = 0; k < BLOCK_SIZE; k++) {
            if (isalpha(block[k])) {
                plaintext[i + k] = (block[k] - key[k % KEY_LENGTH] + 26) % 26 + 'a';
            } else {
                plaintext[i + k] = block[k];
            }
        }
    }
}

int main() {
    char plaintext[1000], ciphertext[1000], key[KEY_LENGTH];
    printf("Enter the plaintext: ");
    fgets(plaintext, sizeof(plaintext), stdin);
    printf("Enter the key: ");
    fgets(key, sizeof(key), stdin);
    encrypt(plaintext, key, ciphertext);
    printf("Ciphertext: %s\n", ciphertext);
    decrypt(ciphertext, key, plaintext);
    printf("Plaintext: %s\n", plaintext);
    return 0;
}