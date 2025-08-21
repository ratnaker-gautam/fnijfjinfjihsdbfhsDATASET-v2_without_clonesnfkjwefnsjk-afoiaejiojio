//Code Llama-13B DATASET v1.0 Category: Cryptography Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 16

void encrypt(char *data, char *key) {
    int i, j, k;
    char plaintext[BLOCK_SIZE];
    char ciphertext[BLOCK_SIZE];

    for (i = 0; i < strlen(data); i += BLOCK_SIZE) {
        for (j = 0; j < BLOCK_SIZE; j++) {
            plaintext[j] = data[i + j];
        }

        for (j = 0; j < BLOCK_SIZE; j++) {
            ciphertext[j] = plaintext[j] ^ key[j];
        }

        for (j = 0; j < BLOCK_SIZE; j++) {
            data[i + j] = ciphertext[j];
        }
    }
}

void decrypt(char *data, char *key) {
    int i, j, k;
    char plaintext[BLOCK_SIZE];
    char ciphertext[BLOCK_SIZE];

    for (i = 0; i < strlen(data); i += BLOCK_SIZE) {
        for (j = 0; j < BLOCK_SIZE; j++) {
            ciphertext[j] = data[i + j];
        }

        for (j = 0; j < BLOCK_SIZE; j++) {
            plaintext[j] = ciphertext[j] ^ key[j];
        }

        for (j = 0; j < BLOCK_SIZE; j++) {
            data[i + j] = plaintext[j];
        }
    }
}

int main() {
    char data[] = "This is a test message.";
    char key[] = "0123456789012345";
    char ciphertext[100];
    char decrypted[100];

    encrypt(data, key);
    printf("Encrypted data: %s\n", data);

    decrypt(data, key);
    printf("Decrypted data: %s\n", data);

    return 0;
}