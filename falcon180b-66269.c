//Falcon-180B DATASET v1.0 Category: Encryption ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(char* key) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(char* plaintext, char* key, char* ciphertext) {
    int i, j;
    for (i = 0, j = 0; i < strlen(plaintext); i += BLOCK_SIZE, j += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        strncpy(block, plaintext + i, BLOCK_SIZE);
        int sum = 0;
        for (int k = 0; k < BLOCK_SIZE; k++) {
            sum += block[k] ^ key[j + k];
        }
        ciphertext[j] = sum;
    }
}

void decrypt(char* ciphertext, char* key, char* plaintext) {
    int i, j;
    for (i = 0, j = 0; i < strlen(ciphertext); i += BLOCK_SIZE, j += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        strncpy(block, ciphertext + i, BLOCK_SIZE);
        int sum = ciphertext[j];
        for (int k = 0; k < BLOCK_SIZE; k++) {
            block[k] = (char) ((sum - key[j + k]) & 0xFF);
        }
        strncat(plaintext, block, BLOCK_SIZE);
    }
}

int main() {
    char plaintext[1000] = "This is a secret message. ";
    char key[KEY_SIZE] = {0};
    generate_key(key);
    char ciphertext[1000] = {0};
    encrypt(plaintext, key, ciphertext);
    printf("Ciphertext: %s\n", ciphertext);
    char decrypted[1000] = {0};
    decrypt(ciphertext, key, decrypted);
    printf("Decrypted message: %s\n", decrypted);
    return 0;
}