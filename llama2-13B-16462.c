//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16

typedef struct {
    uint8_t key[KEY_SIZE];
    uint8_t iv[BLOCK_SIZE];
} context;

void init_context(context *ctx) {
    uint8_t *p;
    for (p = ctx->key; p < ctx->key + KEY_SIZE; p++) {
        *p = rand() % 256;
    }
    for (p = ctx->iv; p < ctx->iv + BLOCK_SIZE; p++) {
        *p = rand() % 256;
    }
}

void encrypt(context *ctx, uint8_t *plaintext, uint8_t *ciphertext) {
    uint8_t *p, *q;
    for (p = plaintext, q = ciphertext; p < plaintext + BLOCK_SIZE; p += BLOCK_SIZE, q += BLOCK_SIZE) {
        uint8_t block = 0;
        for (int i = 0; i < BLOCK_SIZE; i++) {
            block ^= *p++;
        }
        for (int i = 0; i < BLOCK_SIZE; i++) {
            block ^= ctx->key[i];
        }
        for (int i = 0; i < BLOCK_SIZE; i++) {
            *q++ = block;
        }
    }
}

void decrypt(context *ctx, uint8_t *ciphertext, uint8_t *plaintext) {
    uint8_t *p, *q;
    for (p = ciphertext, q = plaintext; p < ciphertext + BLOCK_SIZE; p += BLOCK_SIZE, q += BLOCK_SIZE) {
        uint8_t block = 0;
        for (int i = 0; i < BLOCK_SIZE; i++) {
            block ^= *p++;
        }
        for (int i = 0; i < BLOCK_SIZE; i++) {
            block ^= ctx->key[i];
        }
        for (int i = 0; i < BLOCK_SIZE; i++) {
            *q++ = block;
        }
    }
}

int main() {
    context ctx;
    init_context(&ctx);
    uint8_t plaintext[] = "This is a secret message";
    uint8_t ciphertext[BLOCK_SIZE];

    encrypt(&ctx, plaintext, ciphertext);

    printf("Encrypted message: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x", ciphertext[i]);
    }
    printf("\n");

    decrypt(&ctx, ciphertext, plaintext);

    printf("Decrypted message: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x", plaintext[i]);
    }
    printf("\n");

    return 0;
}