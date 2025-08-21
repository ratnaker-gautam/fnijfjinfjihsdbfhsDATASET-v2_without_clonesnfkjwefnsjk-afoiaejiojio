//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

typedef struct {
    char key[KEY_SIZE];
    int rounds;
} AES_KEY;

void generateKey(char key[KEY_SIZE]) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

void encrypt(char input[BLOCK_SIZE], AES_KEY key, char output[BLOCK_SIZE]) {
    int rounds = key.rounds;
    char state[BLOCK_SIZE];
    memcpy(state, input, BLOCK_SIZE);

    for (int i = 0; i < rounds; i++) {
        for (int j = 0; j < BLOCK_SIZE; j++) {
            state[j] = state[j] ^ key.key[i * BLOCK_SIZE + j];
        }
    }

    memcpy(output, state, BLOCK_SIZE);
}

void decrypt(char input[BLOCK_SIZE], AES_KEY key, char output[BLOCK_SIZE]) {
    int rounds = key.rounds;
    char state[BLOCK_SIZE];
    memcpy(state, input, BLOCK_SIZE);

    for (int i = rounds - 1; i >= 0; i--) {
        for (int j = 0; j < BLOCK_SIZE; j++) {
            state[j] = state[j] ^ key.key[i * BLOCK_SIZE + j];
        }
    }

    memcpy(output, state, BLOCK_SIZE);
}

int main() {
    char input[BLOCK_SIZE] = "Hello, world!";
    char key[KEY_SIZE];
    generateKey(key);
    AES_KEY aesKey = { key, 4 };

    char encrypted[BLOCK_SIZE];
    encrypt(input, aesKey, encrypted);

    printf("Encrypted: %s\n", encrypted);

    char decrypted[BLOCK_SIZE];
    decrypt(encrypted, aesKey, decrypted);

    printf("Decrypted: %s\n", decrypted);

    return 0;
}