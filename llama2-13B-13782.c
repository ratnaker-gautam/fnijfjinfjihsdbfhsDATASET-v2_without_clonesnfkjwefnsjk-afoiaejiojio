//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: modular
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 16
#define KEY_SIZE 16

typedef struct {
    uint8_t key[KEY_SIZE];
    uint8_t iv[BLOCK_SIZE];
} cipher_context;

void init_cipher(cipher_context *ctx, const uint8_t *key, size_t key_len) {
    memset(ctx->key, 0, KEY_SIZE);
    memcpy(ctx->key, key, key_len);
    memset(ctx->iv, 0, BLOCK_SIZE);
}

void encrypt(cipher_context *ctx, const uint8_t *plaintext, size_t plaintext_len, uint8_t *ciphertext) {
    size_t i, j;
    uint8_t block;

    for (i = 0; i < plaintext_len; i += BLOCK_SIZE) {
        block = 0;

        for (j = 0; j < BLOCK_SIZE; j++) {
            block <<= 1;
            block |= plaintext[i + j] ^ ctx->key[j];
        }

        ciphertext[i] = block;
    }
}

void decrypt(cipher_context *ctx, const uint8_t *ciphertext, size_t ciphertext_len, uint8_t *plaintext) {
    size_t i, j;
    uint8_t block;

    for (i = 0; i < ciphertext_len; i += BLOCK_SIZE) {
        block = 0;

        for (j = 0; j < BLOCK_SIZE; j++) {
            block <<= 1;
            block |= ciphertext[i + j] ^ ctx->key[j];
        }

        plaintext[i] = block;
    }
}

int main() {
    cipher_context ctx;
    uint8_t plaintext[100];
    uint8_t ciphertext[100];

    init_cipher(&ctx, "0123456789abcdef", 16);

    plaintext[0] = 'H';
    plaintext[1] = 'E';
    plaintext[2] = 'L';
    plaintext[3] = 'L';
    plaintext[4] = 'O';
    plaintext[5] = '!';

    encrypt(&ctx, plaintext, 6, ciphertext);

    printf("Ciphertext: ");
    for (size_t i = 0; i < 6; i++) {
        printf("%02x", ciphertext[i]);
    }
    printf("\n");

    decrypt(&ctx, ciphertext, 6, plaintext);

    printf("Plaintext: ");
    for (size_t i = 0; i < 6; i++) {
        printf("%02x", plaintext[i]);
    }
    printf("\n");

    return 0;
}