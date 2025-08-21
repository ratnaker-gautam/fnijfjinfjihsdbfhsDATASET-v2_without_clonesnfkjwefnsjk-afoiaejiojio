//Falcon-180B DATASET v1.0 Category: Encryption ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LEN 32
#define MAX_BLOCK_LEN 8

// Encryption algorithm
void encrypt(char* key, char* plaintext, char* ciphertext) {
    int len = strlen(plaintext);
    int n = len / MAX_BLOCK_LEN;
    if (len % MAX_BLOCK_LEN!= 0) {
        n++;
    }
    int i, j;
    for (i = 0; i < n; i++) {
        char block[MAX_BLOCK_LEN] = {0};
        strncpy(block, plaintext + i * MAX_BLOCK_LEN, MAX_BLOCK_LEN);
        for (j = 0; j < MAX_BLOCK_LEN; j++) {
            block[j] = block[j] ^ key[i * MAX_BLOCK_LEN + j % MAX_KEY_LEN];
        }
        strncat(ciphertext, block, MAX_BLOCK_LEN);
    }
}

// Decryption algorithm
void decrypt(char* key, char* ciphertext, char* plaintext) {
    int len = strlen(ciphertext);
    int n = len / MAX_BLOCK_LEN;
    if (len % MAX_BLOCK_LEN!= 0) {
        n++;
    }
    int i, j;
    for (i = 0; i < n; i++) {
        char block[MAX_BLOCK_LEN] = {0};
        strncpy(block, ciphertext + i * MAX_BLOCK_LEN, MAX_BLOCK_LEN);
        for (j = 0; j < MAX_BLOCK_LEN; j++) {
            block[j] = block[j] ^ key[i * MAX_BLOCK_LEN + j % MAX_KEY_LEN];
        }
        strncat(plaintext, block, MAX_BLOCK_LEN);
    }
}

// Main function
int main() {
    char plaintext[MAX_BLOCK_LEN * 10] = "This is a secret message. ";
    char ciphertext[MAX_BLOCK_LEN * 10] = {0};
    char key[MAX_KEY_LEN] = "secretkey";
    encrypt(key, plaintext, ciphertext);
    printf("Encrypted message: %s\n", ciphertext);
    char decrypted_text[MAX_BLOCK_LEN * 10] = {0};
    decrypt(key, ciphertext, decrypted_text);
    printf("Decrypted message: %s\n", decrypted_text);
    return 0;
}