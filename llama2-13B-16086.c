//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16

typedef struct {
    char key[KEY_SIZE];
    char block[BLOCK_SIZE];
} cipher_state;

void init_cipher(cipher_state *state) {
    // Generate a random key
    for (int i = 0; i < KEY_SIZE; i++) {
        state->key[i] = rand() % 256;
    }
}

void encrypt(cipher_state *state, const char *plaintext) {
    // XOR the plaintext with the key
    for (int i = 0; i < strlen(plaintext); i++) {
        state->block[i] = plaintext[i] ^ state->key[i % KEY_SIZE];
    }
}

void decrypt(cipher_state *state, const char *ciphertext) {
    // XOR the ciphertext with the key (in reverse)
    for (int i = 0; i < strlen(ciphertext); i++) {
        state->block[i] = ciphertext[i] ^ (state->key[i % KEY_SIZE] + 255);
    }
}

int main() {
    cipher_state state;
    init_cipher(&state);

    char plaintext[] = "The quick brown fox jumps over the lazy dog.";
    char ciphertext[strlen(plaintext) * BLOCK_SIZE];

    encrypt(&state, plaintext);
    for (int i = 0; i < BLOCK_SIZE; i++) {
        ciphertext[i] = state.block[i];
    }

    decrypt(&state, ciphertext);

    printf("Decrypted message: %s\n", plaintext);

    return 0;
}