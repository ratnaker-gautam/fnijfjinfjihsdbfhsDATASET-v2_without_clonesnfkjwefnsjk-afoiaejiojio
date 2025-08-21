//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#define BLOCK_SIZE 16
#define KEY_SIZE 128

typedef struct {
    uint8_t key[KEY_SIZE];
    uint8_t iv[BLOCK_SIZE];
} ctx_t;

void init_ctx(ctx_t *ctx) {
    // Generate a random key and IV
    generate_random_key(ctx->key, KEY_SIZE);
    generate_random_iv(ctx->iv, BLOCK_SIZE);
}

void encrypt(ctx_t *ctx, const uint8_t *plaintext, uint8_t *ciphertext) {
    // Perform encryption
    for (size_t i = 0; i < strlen(plaintext); i += BLOCK_SIZE) {
        size_t j = i + BLOCK_SIZE > strlen(plaintext) ? strlen(plaintext) - i : 0;
        uint8_t block[BLOCK_SIZE];
        for (size_t k = 0; k < BLOCK_SIZE; k++) {
            block[k] = plaintext[i + k] ^ ctx->key[k];
        }
        xor_block(ciphertext, block, j);
    }
}

void decrypt(ctx_t *ctx, const uint8_t *ciphertext, uint8_t *plaintext) {
    // Perform decryption
    for (size_t i = 0; i < strlen(ciphertext); i += BLOCK_SIZE) {
        size_t j = i + BLOCK_SIZE > strlen(ciphertext) ? strlen(ciphertext) - i : 0;
        uint8_t block[BLOCK_SIZE];
        for (size_t k = 0; k < BLOCK_SIZE; k++) {
            block[k] = ciphertext[i + k] ^ ctx->key[k];
        }
        xor_block(plaintext, block, j);
    }
}

void generate_random_key(uint8_t *key, size_t size) {
    // Generate a random key
    for (size_t i = 0; i < size; i++) {
        key[i] = rand() % 256;
    }
}

void generate_random_iv(uint8_t *iv, size_t size) {
    // Generate a random IV
    for (size_t i = 0; i < size; i++) {
        iv[i] = rand() % 256;
    }
}

void xor_block(uint8_t *dest, const uint8_t *src, size_t size) {
    // Perform a block XOR operation
    for (size_t i = 0; i < size; i++) {
        dest[i] = src[i] ^ dest[i];
    }
}

int main() {
    ctx_t ctx;
    init_ctx(&ctx);

    uint8_t plaintext[] = "Hello, World!";
    uint8_t ciphertext[strlen(plaintext)];

    encrypt(&ctx, plaintext, ciphertext);

    uint8_t decrypted[strlen(ciphertext)];
    decrypt(&ctx, ciphertext, decrypted);

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);
    printf("Decrypted: %s\n", decrypted);

    return 0;
}