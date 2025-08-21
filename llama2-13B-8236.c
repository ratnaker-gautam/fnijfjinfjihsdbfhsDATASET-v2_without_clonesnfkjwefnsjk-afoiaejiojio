//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#define BLOCK_SIZE 16
#define KEY_SIZE 16

typedef struct {
    uint8_t key[KEY_SIZE];
    uint8_t iv[BLOCK_SIZE];
} encryption_context;

void init_context(encryption_context *ctx) {
    for (int i = 0; i < KEY_SIZE; i++) {
        ctx->key[i] = rand() & 0xFF;
    }
    for (int i = 0; i < BLOCK_SIZE; i++) {
        ctx->iv[i] = rand() & 0xFF;
    }
}

void encrypt(encryption_context *ctx, const uint8_t *plaintext, uint8_t *ciphertext) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        uint8_t temp = plaintext[i] ^ ctx->key[i % KEY_SIZE];
        ciphertext[i] = temp ^ ctx->iv[i];
    }
}

void decrypt(encryption_context *ctx, const uint8_t *ciphertext, uint8_t *plaintext) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        uint8_t temp = ciphertext[i] ^ ctx->iv[i];
        plaintext[i] = temp ^ ctx->key[i % KEY_SIZE];
    }
}

int main() {
    encryption_context ctx;
    init_context(&ctx);

    uint8_t plaintext[BLOCK_SIZE] = "Hello, world!";
    uint8_t ciphertext[BLOCK_SIZE];

    encrypt(&ctx, plaintext, ciphertext);

    printf("Ciphertext: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x", ciphertext[i]);
    }
    printf("\n");

    decrypt(&ctx, ciphertext, plaintext);

    printf("Plaintext: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x", plaintext[i]);
    }
    printf("\n");

    return 0;
}