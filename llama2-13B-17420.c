//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: modular
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#define BLOCK_SIZE 16
#define KEY_SIZE 16

typedef struct {
    uint8_t key[KEY_SIZE];
    uint8_t block[BLOCK_SIZE];
} encryption_ctx;

void init_ctx(encryption_ctx *ctx) {
    memset(ctx->key, 0, KEY_SIZE);
    memset(ctx->block, 0, BLOCK_SIZE);
}

void encrypt(encryption_ctx *ctx, const uint8_t *plaintext, uint8_t *ciphertext) {
    int i, j;
    for (i = 0; i < BLOCK_SIZE; i++) {
        for (j = 0; j < KEY_SIZE; j++) {
            uint8_t temp = plaintext[i] + ctx->key[j];
            ciphertext[i] = temp % 256;
        }
    }
}

void decrypt(encryption_ctx *ctx, const uint8_t *ciphertext, uint8_t *plaintext) {
    int i, j;
    for (i = 0; i < BLOCK_SIZE; i++) {
        for (j = 0; j < KEY_SIZE; j++) {
            uint8_t temp = ciphertext[i] - ctx->key[j];
            plaintext[i] = temp % 256;
        }
    }
}

int main() {
    encryption_ctx ctx;
    uint8_t plaintext[BLOCK_SIZE] = "Hello, World!";
    uint8_t ciphertext[BLOCK_SIZE];

    init_ctx(&ctx);
    encrypt(&ctx, plaintext, ciphertext);
    decrypt(&ctx, ciphertext, plaintext);

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);

    return 0;
}