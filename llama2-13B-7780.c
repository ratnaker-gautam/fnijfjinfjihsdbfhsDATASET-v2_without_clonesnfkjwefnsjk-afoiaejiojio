//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: portable
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16

typedef struct {
    uint8_t key[KEY_SIZE];
    uint8_t block[BLOCK_SIZE];
} encryption_ctx;

void init_ctx(encryption_ctx *ctx) {
    uint8_t i;
    for (i = 0; i < KEY_SIZE; i++) {
        ctx->key[i] = i % 2 ? 0x01 : 0x00;
    }
    memset(ctx->block, 0, sizeof(ctx->block));
}

void encrypt(encryption_ctx *ctx, const uint8_t *plaintext, uint8_t *ciphertext) {
    uint8_t i, j, k;
    for (i = 0; i < strlen(plaintext); i++) {
        for (j = 0; j < KEY_SIZE; j++) {
            k = (ctx->key[j] + plaintext[i]) % 2 ? 0x01 : 0x00;
            ctx->block[i] = (ctx->block[i] + k) % 2 ? 0x01 : 0x00;
        }
    }
    memcpy(ciphertext, ctx->block, strlen(plaintext));
}

void decrypt(encryption_ctx *ctx, const uint8_t *ciphertext, uint8_t *plaintext) {
    uint8_t i, j, k;
    for (i = 0; i < strlen(ciphertext); i++) {
        for (j = 0; j < KEY_SIZE; j++) {
            k = (ctx->key[j] + ciphertext[i]) % 2 ? 0x01 : 0x00;
            ctx->block[i] = (ctx->block[i] + k) % 2 ? 0x01 : 0x00;
        }
    }
    memcpy(plaintext, ctx->block, strlen(ciphertext));
}

int main() {
    encryption_ctx ctx;
    uint8_t plaintext[] = "Hello, world!";
    uint8_t ciphertext[strlen(plaintext)];
    uint8_t plaintext_decrypted[strlen(plaintext)];

    init_ctx(&ctx);
    encrypt(&ctx, plaintext, ciphertext);
    decrypt(&ctx, ciphertext, plaintext_decrypted);

    printf("Original plaintext: %s\n", plaintext);
    printf("Encrypted ciphertext: %s\n", ciphertext);
    printf("Decrypted plaintext: %s\n", plaintext_decrypted);

    return 0;
}