//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>

#define BLOCK_SIZE 16
#define KEY_SIZE 128

typedef struct {
    uint8_t key[KEY_SIZE];
    uint8_t iv[BLOCK_SIZE];
} encryption_context_t;

void init_context(encryption_context_t *ctx) {
    // Generate a random key and initialization vector
    for (int i = 0; i < KEY_SIZE; i++) {
        ctx->key[i] = rand() & 0xFF;
    }
    for (int i = 0; i < BLOCK_SIZE; i++) {
        ctx->iv[i] = rand() & 0xFF;
    }
}

void encrypt(encryption_context_t *ctx, const uint8_t *plaintext, uint8_t *ciphertext) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        // XOR the plaintext with the key and the initialization vector
        ciphertext[i] = plaintext[i] ^ ctx->key[i] ^ ctx->iv[i];
    }
}

void decrypt(encryption_context_t *ctx, const uint8_t *ciphertext, uint8_t *plaintext) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        // XOR the ciphertext with the key and the initialization vector
        plaintext[i] = ciphertext[i] ^ ctx->key[i] ^ ctx->iv[i];
    }
}

int main() {
    encryption_context_t ctx;
    uint8_t plaintext[BLOCK_SIZE];
    uint8_t ciphertext[BLOCK_SIZE];

    // Initialize the context
    init_context(&ctx);

    // Set the plaintext
    for (int i = 0; i < BLOCK_SIZE; i++) {
        plaintext[i] = i % 2 == 0 ? 'a' : 'b';
    }

    // Encrypt the plaintext
    encrypt(&ctx, plaintext, ciphertext);

    // Print the ciphertext
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%c", ciphertext[i]);
    }

    // Decrypt the ciphertext
    decrypt(&ctx, ciphertext, plaintext);

    // Print the decrypted plaintext
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%c", plaintext[i]);
    }

    return 0;
}