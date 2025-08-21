//LLAMA2-13B DATASET v1.0 Category: Modern Encryption ; Style: protected
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 16

typedef struct {
    uint8_t key[KEY_LENGTH];
    uint8_t block[BLOCK_SIZE];
} encryption_context;

void init_context(encryption_context *ctx) {
    uint8_t i;
    for (i = 0; i < KEY_LENGTH; i++) {
        ctx->key[i] = (uint8_t)rand();
    }
}

void encrypt(encryption_context *ctx, const uint8_t *plaintext, uint8_t *ciphertext) {
    uint8_t i, j;
    for (i = 0; i < BLOCK_SIZE; i++) {
        for (j = 0; j < KEY_LENGTH; j++) {
            ctx->block[i] = (ctx->block[i] + ctx->key[j]) % 256;
        }
        ciphertext[i] = ctx->block[i];
    }
}

void decrypt(encryption_context *ctx, const uint8_t *ciphertext, uint8_t *plaintext) {
    uint8_t i, j;
    for (i = 0; i < BLOCK_SIZE; i++) {
        for (j = 0; j < KEY_LENGTH; j++) {
            ctx->block[i] = (ctx->block[i] - ctx->key[j]) % 256;
        }
        plaintext[i] = ctx->block[i];
    }
}

int main() {
    encryption_context ctx;
    uint8_t plaintext[BLOCK_SIZE];
    uint8_t ciphertext[BLOCK_SIZE];

    init_context(&ctx);
    for (int i = 0; i < BLOCK_SIZE; i++) {
        plaintext[i] = (uint8_t)i;
    }

    encrypt(&ctx, plaintext, ciphertext);

    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x", ciphertext[i]);
    }

    decrypt(&ctx, ciphertext, plaintext);

    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x", plaintext[i]);
    }

    return 0;
}