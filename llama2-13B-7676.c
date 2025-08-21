//LLAMA2-13B DATASET v1.0 Category: Modern Encryption ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <assert.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 16

typedef struct {
    uint8_t key[KEY_LENGTH];
    uint8_t block[BLOCK_SIZE];
} encryption_context;

void init_context(encryption_context *ctx) {
    uint8_t i;
    for (i = 0; i < KEY_LENGTH; i++) {
        ctx->key[i] = (uint8_t)rand() & 0xFF;
    }
}

void encrypt(encryption_context *ctx, uint8_t *plaintext) {
    uint8_t i, j;
    for (i = 0; i < BLOCK_SIZE; i++) {
        for (j = 0; j < KEY_LENGTH; j++) {
            uint8_t temp = ctx->key[j] ^ plaintext[i];
            plaintext[i] = ctx->key[j] = temp;
        }
    }
}

void decrypt(encryption_context *ctx, uint8_t *ciphertext) {
    uint8_t i, j;
    for (i = 0; i < BLOCK_SIZE; i++) {
        for (j = 0; j < KEY_LENGTH; j++) {
            uint8_t temp = ctx->key[j] ^ ciphertext[i];
            ciphertext[i] = ctx->key[j] = temp;
        }
    }
}

int main() {
    encryption_context ctx;
    uint8_t plaintext[BLOCK_SIZE];
    uint8_t ciphertext[BLOCK_SIZE];

    init_context(&ctx);

    // Initialize plaintext
    for (int i = 0; i < BLOCK_SIZE; i++) {
        plaintext[i] = (uint8_t)i;
    }

    // Encrypt plaintext
    encrypt(&ctx, plaintext);

    // Print ciphertext
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x", ciphertext[i]);
    }

    // Decrypt ciphertext
    decrypt(&ctx, ciphertext);

    // Print decrypted plaintext
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x", plaintext[i]);
    }

    return 0;
}