//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16

typedef struct {
    uint8_t key[KEY_SIZE];
    uint8_t block[BLOCK_SIZE];
} encryption_context_t;

void init_context(encryption_context_t* ctx) {
    memset(ctx->key, 0, KEY_SIZE);
}

void encrypt(encryption_context_t* ctx, const uint8_t* plaintext, uint8_t* ciphertext) {
    uint8_t i, j, k;
    for (i = 0; i < BLOCK_SIZE; i++) {
        for (j = 0; j < KEY_SIZE; j++) {
            k = (i * KEY_SIZE + j) % BLOCK_SIZE;
            ciphertext[k] = (plaintext[i] + ctx->key[j]) % 256;
        }
    }
}

void decrypt(encryption_context_t* ctx, const uint8_t* ciphertext, uint8_t* plaintext) {
    uint8_t i, j, k;
    for (i = 0; i < BLOCK_SIZE; i++) {
        for (j = 0; j < KEY_SIZE; j++) {
            k = (i * KEY_SIZE + j) % BLOCK_SIZE;
            plaintext[i] = (ciphertext[k] - ctx->key[j]) % 256;
        }
    }
}

int main() {
    encryption_context_t ctx;
    uint8_t plaintext[BLOCK_SIZE];
    uint8_t ciphertext[BLOCK_SIZE];

    init_context(&ctx);

    // plaintext
    for (int i = 0; i < BLOCK_SIZE; i++) {
        plaintext[i] = i % 256;
    }

    encrypt(&ctx, plaintext, ciphertext);

    // decrypt
    decrypt(&ctx, ciphertext, plaintext);

    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%d", plaintext[i]);
    }

    return 0;
}