//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define BLOCK_SIZE 16
#define KEY_SIZE 16

typedef struct {
    uint8_t key[KEY_SIZE];
    uint8_t iv[BLOCK_SIZE];
} context;

void init_context(context *ctx) {
    for (int i = 0; i < KEY_SIZE; i++) {
        ctx->key[i] = (uint8_t)rand();
    }
    for (int i = 0; i < BLOCK_SIZE; i++) {
        ctx->iv[i] = (uint8_t)rand();
    }
}

void encrypt(context *ctx, uint8_t *plaintext, uint8_t *ciphertext) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        uint8_t temp = plaintext[i] + ctx->iv[i];
        temp = (temp << 4) | (temp >> 4);
        temp = temp ^ ctx->key[i];
        ciphertext[i] = temp;
    }
}

void decrypt(context *ctx, uint8_t *ciphertext, uint8_t *plaintext) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        uint8_t temp = ciphertext[i] ^ ctx->key[i];
        temp = (temp << 4) | (temp >> 4);
        temp = temp - ctx->iv[i];
        plaintext[i] = temp;
    }
}

int main() {
    context ctx;
    init_context(&ctx);

    uint8_t plaintext[BLOCK_SIZE] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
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