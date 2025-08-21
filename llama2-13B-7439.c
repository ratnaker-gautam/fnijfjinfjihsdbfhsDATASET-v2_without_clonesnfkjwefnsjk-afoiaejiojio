//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

#define BLOCK_SIZE 16
#define KEY_SIZE 16

typedef struct {
    uint8_t key[KEY_SIZE];
    uint8_t iv[BLOCK_SIZE];
} context;

void init_context(context *ctx) {
    for (int i = 0; i < KEY_SIZE; i++) {
        ctx->key[i] = (uint8_t)rand() & 0xFF;
    }
    for (int i = 0; i < BLOCK_SIZE; i++) {
        ctx->iv[i] = (uint8_t)rand() & 0xFF;
    }
}

void encrypt(context *ctx, uint8_t *plaintext, uint8_t *ciphertext) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        uint8_t temp = plaintext[i] ^ ctx->key[i % KEY_SIZE];
        ciphertext[i] = temp ^ ctx->iv[i];
    }
}

void decrypt(context *ctx, uint8_t *ciphertext, uint8_t *plaintext) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        uint8_t temp = ciphertext[i] ^ ctx->key[i % KEY_SIZE];
        plaintext[i] = temp ^ ctx->iv[i];
    }
}

int main() {
    context ctx;
    uint8_t plaintext[BLOCK_SIZE];
    uint8_t ciphertext[BLOCK_SIZE];

    init_context(&ctx);

    for (int i = 0; i < BLOCK_SIZE; i++) {
        plaintext[i] = (uint8_t)i;
    }

    encrypt(&ctx, plaintext, ciphertext);

    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%d ", ciphertext[i]);
    }

    decrypt(&ctx, ciphertext, plaintext);

    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%d ", plaintext[i]);
    }

    return 0;
}