//Falcon-180B DATASET v1.0 Category: Encryption ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

void encrypt(unsigned char *plaintext, int plaintext_len, unsigned char *key, unsigned char *ciphertext) {
    int i, j;
    unsigned char state[4] = {0};

    for (i = 0; i < plaintext_len; i += BLOCK_SIZE) {
        for (j = 0; j < BLOCK_SIZE && i + j < plaintext_len; j++) {
            state[j % 4] ^= plaintext[i + j];
        }

        for (j = 0; j < BLOCK_SIZE; j++) {
            ciphertext[i + j] = state[j] ^ key[j % KEY_LENGTH];
        }
    }
}

void decrypt(unsigned char *ciphertext, int ciphertext_len, unsigned char *key, unsigned char *plaintext) {
    int i, j;
    unsigned char state[4] = {0};

    for (i = 0; i < ciphertext_len; i += BLOCK_SIZE) {
        for (j = 0; j < BLOCK_SIZE && i + j < ciphertext_len; j++) {
            state[j % 4] ^= ciphertext[i + j];
        }

        for (j = 0; j < BLOCK_SIZE; j++) {
            plaintext[i + j] = state[j] ^ key[j % KEY_LENGTH];
        }
    }
}

int main() {
    unsigned char plaintext[] = "Hello, World!";
    int plaintext_len = strlen((char*)plaintext);

    unsigned char key[] = "mysecretkey1234";
    int key_len = strlen((char*)key);

    if (key_len!= KEY_LENGTH) {
        printf("Error: Key length must be %d bytes\n", KEY_LENGTH);
        return 1;
    }

    unsigned char ciphertext[plaintext_len + 1];
    int ciphertext_len;

    encrypt(plaintext, plaintext_len, key, ciphertext);
    ciphertext_len = strlen((char*)ciphertext);

    printf("Encrypted text: %s\n", ciphertext);

    decrypt(ciphertext, ciphertext_len, key, plaintext);

    printf("Decrypted text: %s\n", plaintext);

    return 0;
}