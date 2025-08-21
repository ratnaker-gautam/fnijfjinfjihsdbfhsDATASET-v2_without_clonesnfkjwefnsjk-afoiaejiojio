//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16

typedef struct {
    char key[KEY_SIZE];
    char iv[BLOCK_SIZE];
} encryption_context;

void init_context(encryption_context *ctx) {
    // Generate a random key and initialization vector
    ctx->key[0] = rand() % 256;
    for (int i = 1; i < KEY_SIZE; i++) {
        ctx->key[i] = ctx->key[i - 1] + (rand() % 256);
    }
    for (int i = 0; i < BLOCK_SIZE; i++) {
        ctx->iv[i] = rand() % 256;
    }
}

void encrypt(encryption_context *ctx, char *plaintext) {
    // Iterate over each block of the plaintext
    for (int i = 0; i < strlen(plaintext); i += BLOCK_SIZE) {
        // Generate a random padding byte
        char padding = rand() % 256;

        // Encrypt the block
        for (int j = 0; j < BLOCK_SIZE; j++) {
            ctx->key[j] = (ctx->key[j] + padding) % 256;
        }

        // XOR the encryption key with the plaintext block
        for (int j = 0; j < BLOCK_SIZE; j++) {
            plaintext[i + j] = ctx->key[j] ^ plaintext[i + j];
        }
    }
}

void decrypt(encryption_context *ctx, char *ciphertext) {
    // Iterate over each block of the ciphertext
    for (int i = 0; i < strlen(ciphertext); i += BLOCK_SIZE) {
        // Generate a random padding byte
        char padding = rand() % 256;

        // Decrypt the block
        for (int j = 0; j < BLOCK_SIZE; j++) {
            ctx->key[j] = (ctx->key[j] + padding) % 256;
        }

        // XOR the encryption key with the ciphertext block
        for (int j = 0; j < BLOCK_SIZE; j++) {
            ciphertext[i + j] = ctx->key[j] ^ ciphertext[i + j];
        }
    }
}

int main() {
    encryption_context ctx;
    init_context(&ctx);

    char plaintext[] = "This is a secret message";
    char ciphertext[strlen(plaintext)];

    encrypt(&ctx, plaintext);
    strcpy(ciphertext, plaintext);

    decrypt(&ctx, ciphertext);

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);

    return 0;
}