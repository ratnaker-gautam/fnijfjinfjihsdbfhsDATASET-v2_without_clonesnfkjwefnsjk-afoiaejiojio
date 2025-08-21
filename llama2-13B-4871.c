//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: modular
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
        ctx->key[i] = rand() & 0xFF;
    }
    for (int i = 0; i < BLOCK_SIZE; i++) {
        ctx->iv[i] = rand() & 0xFF;
    }
}

void encrypt(context *ctx, uint8_t *plaintext, uint8_t *ciphertext) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        uint8_t temp = plaintext[i] ^ ctx->key[i];
        ciphertext[i] = temp;
    }
}

void decrypt(context *ctx, uint8_t *ciphertext, uint8_t *plaintext) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        uint8_t temp = ciphertext[i] ^ ctx->key[i];
        plaintext[i] = temp;
    }
}

int main() {
    context ctx;
    uint8_t plaintext[BLOCK_SIZE];
    uint8_t ciphertext[BLOCK_SIZE];

    init_context(&ctx);

    // Set plaintext
    for (int i = 0; i < BLOCK_SIZE; i++) {
        plaintext[i] = i % 2 ? 0x01 : 0x00;
    }

    // Encrypt plaintext
    encrypt(&ctx, plaintext, ciphertext);

    // Print ciphertext
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x", ciphertext[i]);
    }

    // Decrypt ciphertext
    decrypt(&ctx, ciphertext, plaintext);

    // Print plaintext
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x", plaintext[i]);
    }

    return 0;
}