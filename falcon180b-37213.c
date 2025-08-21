//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void encrypt(char *key, char *plaintext, char *ciphertext) {
    int i, j, k;
    char *ip = plaintext;
    char *iv = key;
    char *op = ciphertext;

    for (i = 0; i < strlen(plaintext); i += BLOCK_SIZE) {
        for (j = 0; j < BLOCK_SIZE && i + j < strlen(plaintext); j++) {
            op[j] = ip[i + j] ^ iv[j % KEY_SIZE];
        }
        iv += BLOCK_SIZE;
    }
}

void decrypt(char *key, char *ciphertext, char *plaintext) {
    int i, j, k;
    char *ip = ciphertext;
    char *iv = key;
    char *op = plaintext;

    for (i = 0; i < strlen(ciphertext); i += BLOCK_SIZE) {
        for (j = 0; j < BLOCK_SIZE && i + j < strlen(ciphertext); j++) {
            op[j] = ip[i + j] ^ iv[j % KEY_SIZE];
        }
        iv += BLOCK_SIZE;
    }
}

int main() {
    char *key = "secretkey12345";
    char *plaintext = "This is a secret message.";
    char *ciphertext;
    int i;

    ciphertext = (char *) malloc(strlen(plaintext) + 1);

    encrypt(key, plaintext, ciphertext);

    printf("Encrypted message: %s\n", ciphertext);

    decrypt(key, ciphertext, plaintext);

    printf("Decrypted message: %s\n", plaintext);

    free(ciphertext);

    return 0;
}