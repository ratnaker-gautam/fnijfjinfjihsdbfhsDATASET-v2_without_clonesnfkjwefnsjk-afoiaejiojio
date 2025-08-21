//Falcon-180B DATASET v1.0 Category: Encryption ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY "secret_key"
#define BLOCK_SIZE 16

void encrypt(char* plaintext, int length, char* ciphertext) {
    int i, j;
    char key[BLOCK_SIZE];
    strncpy(key, KEY, BLOCK_SIZE);
    for (i = 0; i < length; i += BLOCK_SIZE) {
        for (j = 0; j < BLOCK_SIZE && i + j < length; j++) {
            ciphertext[i + j] = plaintext[i + j] ^ key[j];
        }
    }
}

void decrypt(char* ciphertext, int length, char* plaintext) {
    int i, j;
    char key[BLOCK_SIZE];
    strncpy(key, KEY, BLOCK_SIZE);
    for (i = 0; i < length; i += BLOCK_SIZE) {
        for (j = 0; j < BLOCK_SIZE && i + j < length; j++) {
            plaintext[i + j] = ciphertext[i + j] ^ key[j];
        }
    }
}

int main() {
    char plaintext[1000] = "This is a secret message. ";
    int plaintext_length = strlen(plaintext);
    char ciphertext[1000];
    int ciphertext_length;

    encrypt(plaintext, plaintext_length, ciphertext);
    ciphertext_length = strlen(ciphertext);

    printf("Plaintext: %s\n", plaintext);
    printf("Plaintext length: %d\n", plaintext_length);
    printf("Ciphertext: %s\n", ciphertext);
    printf("Ciphertext length: %d\n", ciphertext_length);

    decrypt(ciphertext, ciphertext_length, plaintext);

    printf("Decrypted plaintext: %s\n", plaintext);
    printf("Decrypted plaintext length: %d\n", strlen(plaintext));

    return 0;
}