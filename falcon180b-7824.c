//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(char *key, int key_size) {
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(char *plaintext, char *key, char *ciphertext) {
    int i, j;
    char state[BLOCK_SIZE];

    for (i = 0, j = 0; i < strlen(plaintext); i += BLOCK_SIZE, j += BLOCK_SIZE) {
        strncpy(state, plaintext + i, BLOCK_SIZE);
        for (int k = 0; k < BLOCK_SIZE; k++) {
            state[k] ^= key[j % KEY_SIZE];
        }
        strcat(ciphertext, state);
    }
}

void decrypt(char *ciphertext, char *key, char *plaintext) {
    int i, j;
    char state[BLOCK_SIZE];

    for (i = 0, j = 0; i < strlen(ciphertext); i += BLOCK_SIZE, j += BLOCK_SIZE) {
        strncpy(state, ciphertext + i, BLOCK_SIZE);
        for (int k = 0; k < BLOCK_SIZE; k++) {
            state[k] ^= key[j % KEY_SIZE];
        }
        strcat(plaintext, state);
    }
}

int main() {
    char plaintext[100], ciphertext[100], key[KEY_SIZE];
    int key_size = KEY_SIZE, block_size = BLOCK_SIZE;

    generate_key(key, key_size);

    printf("Plaintext: ");
    scanf("%s", plaintext);

    encrypt(plaintext, key, ciphertext);

    printf("Ciphertext: %s\n", ciphertext);

    decrypt(ciphertext, key, plaintext);

    printf("Decrypted plaintext: %s\n", plaintext);

    return 0;
}