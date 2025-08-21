//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: secure
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16

typedef struct {
    uint8_t key[KEY_SIZE];
    uint8_t iv[BLOCK_SIZE];
} context;

void init_context(context *ctx) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        ctx->key[i] = rand() & 0xFF;
    }
    memset(ctx->iv, 0, BLOCK_SIZE);
}

void encrypt(context *ctx, uint8_t *plaintext, uint8_t *ciphertext) {
    int i, j;
    for (i = 0; i < BLOCK_SIZE; i++) {
        uint8_t temp = plaintext[i] ^ ctx->key[i % KEY_SIZE];
        ciphertext[i] = temp;
        for (j = i + 1; j < BLOCK_SIZE; j++) {
            temp = (temp << 1) ^ (plaintext[j] ^ ctx->key[j % KEY_SIZE]);
            ciphertext[j] = temp;
        }
    }
}

void decrypt(context *ctx, uint8_t *ciphertext, uint8_t *plaintext) {
    int i, j;
    for (i = 0; i < BLOCK_SIZE; i++) {
        uint8_t temp = ciphertext[i] ^ ctx->key[i % KEY_SIZE];
        plaintext[i] = temp;
        for (j = i + 1; j < BLOCK_SIZE; j++) {
            temp = (temp << 1) ^ (ciphertext[j] ^ ctx->key[j % KEY_SIZE]);
            plaintext[j] = temp;
        }
    }
}

int main() {
    context ctx;
    uint8_t plaintext[BLOCK_SIZE];
    uint8_t ciphertext[BLOCK_SIZE];

    init_context(&ctx);
    for (int i = 0; i < BLOCK_SIZE; i++) {
        plaintext[i] = i % 2 == 0 ? 0x01 : 0x5A;
    }

    encrypt(&ctx, plaintext, ciphertext);
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x", ciphertext[i]);
    }
    printf("\n");

    decrypt(&ctx, ciphertext, plaintext);
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x", plaintext[i]);
    }
    printf("\n");

    return 0;
}