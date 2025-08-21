//Falcon-180B DATASET v1.0 Category: Encryption ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

void generate_key(char* key) {
    int i;
    for(i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(char* plaintext, char* key, char* ciphertext) {
    int i, j, k;
    char block[BLOCK_SIZE];

    for(i = 0; i < strlen(plaintext); i += BLOCK_SIZE) {
        strncpy(block, plaintext + i, BLOCK_SIZE);
        for(j = 0; j < BLOCK_SIZE; j++) {
            plaintext[i + j] = block[j] ^ key[j % KEY_LENGTH];
        }
    }
}

void decrypt(char* ciphertext, char* key, char* plaintext) {
    int i, j, k;
    char block[BLOCK_SIZE];

    for(i = 0; i < strlen(ciphertext); i += BLOCK_SIZE) {
        strncpy(block, ciphertext + i, BLOCK_SIZE);
        for(j = 0; j < BLOCK_SIZE; j++) {
            plaintext[i + j] = block[j] ^ key[j % KEY_LENGTH];
        }
    }
}

int main() {
    char plaintext[100] = "Hello, world!";
    char key[KEY_LENGTH];
    char ciphertext[100];

    generate_key(key);
    encrypt(plaintext, key, ciphertext);
    printf("Encrypted: %s\n", ciphertext);

    strcpy(plaintext, ciphertext);
    decrypt(plaintext, key, plaintext);
    printf("Decrypted: %s\n", plaintext);

    return 0;
}