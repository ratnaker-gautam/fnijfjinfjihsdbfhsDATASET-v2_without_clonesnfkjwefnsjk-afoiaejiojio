//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16

typedef struct {
    unsigned char key[KEY_SIZE];
    unsigned char block[BLOCK_SIZE];
} encryption_ctx;

void init_ctx(encryption_ctx *ctx) {
    unsigned int i;
    for (i = 0; i < KEY_SIZE; i++) {
        ctx->key[i] = (unsigned char)rand() % 256;
    }
}

void encrypt(encryption_ctx *ctx, unsigned char *plaintext) {
    unsigned int i, j;
    for (i = 0; i < BLOCK_SIZE; i++) {
        for (j = 0; j < KEY_SIZE; j++) {
            ctx->block[i] = (ctx->block[i] + ctx->key[j]) % 256;
        }
        plaintext[i] = ctx->block[i];
    }
}

void decrypt(encryption_ctx *ctx, unsigned char *ciphertext) {
    unsigned int i, j;
    for (i = 0; i < BLOCK_SIZE; i++) {
        for (j = 0; j < KEY_SIZE; j++) {
            ctx->block[i] = (ctx->block[i] - ctx->key[j]) % 256;
        }
        ciphertext[i] = ctx->block[i];
    }
}

int main() {
    encryption_ctx ctx;
    unsigned char plaintext[] = "Hello, World!";
    unsigned char ciphertext[BLOCK_SIZE];

    init_ctx(&ctx);
    encrypt(&ctx, plaintext);
    decrypt(&ctx, ciphertext);

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);

    return 0;
}