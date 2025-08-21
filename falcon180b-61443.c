//Falcon-180B DATASET v1.0 Category: Encryption ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_LEN 16
#define BLOCK_LEN 8

void encrypt(char *key, char *plaintext, char *ciphertext) {
    int i, j, len = strlen(plaintext);
    char state[BLOCK_LEN] = {0};
    for (i = 0; i < len; i += BLOCK_LEN) {
        for (j = 0; j < BLOCK_LEN && i + j < len; j++) {
            state[j] = plaintext[i + j];
        }
        encrypt_block(key, state, ciphertext + i);
    }
}

void decrypt(char *key, char *ciphertext, char *plaintext) {
    int i, j, len = strlen(ciphertext);
    char state[BLOCK_LEN] = {0};
    for (i = 0; i < len; i += BLOCK_LEN) {
        for (j = 0; j < BLOCK_LEN && i + j < len; j++) {
            state[j] = ciphertext[i + j];
        }
        decrypt_block(key, state, plaintext + i);
    }
}

void encrypt_block(char *key, char *state, char *ciphertext) {
    int i, j;
    for (i = 0; i < KEY_LEN; i++) {
        for (j = 0; j < BLOCK_LEN; j++) {
            ciphertext[j * KEY_LEN + i] = state[j] ^ key[i];
        }
    }
}

void decrypt_block(char *key, char *state, char *plaintext) {
    int i, j;
    for (i = 0; i < KEY_LEN; i++) {
        for (j = 0; j < BLOCK_LEN; j++) {
            plaintext[j * KEY_LEN + i] = state[j] ^ key[i];
        }
    }
}

int main() {
    char key[KEY_LEN + 1] = "mysecretkey";
    char plaintext[100] = "Hello, world!";
    char ciphertext[100] = {0};
    char decrypted_text[100] = {0};

    encrypt(key, plaintext, ciphertext);
    printf("Encrypted text: %s\n", ciphertext);

    decrypt(key, ciphertext, decrypted_text);
    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}