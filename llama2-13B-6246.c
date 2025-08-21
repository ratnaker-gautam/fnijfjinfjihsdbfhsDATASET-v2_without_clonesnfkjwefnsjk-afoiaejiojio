//LLAMA2-13B DATASET v1.0 Category: Modern Encryption ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>

#define BLOCK_SIZE 16
#define KEY_SIZE 24

typedef struct {
    uint8_t key[KEY_SIZE];
    uint8_t iv[BLOCK_SIZE];
} aes_context;

void aes_init(aes_context *ctx, const uint8_t *key) {
    uint8_t i;
    for (i = 0; i < KEY_SIZE; i++) {
        ctx->key[i] = key[i];
    }
    for (i = 0; i < BLOCK_SIZE; i++) {
        ctx->iv[i] = i;
    }
}

void aes_encrypt(aes_context *ctx, const uint8_t *plaintext, uint8_t *ciphertext) {
    uint8_t i, j;
    for (i = 0; i < BLOCK_SIZE; i++) {
        uint8_t temp = plaintext[i];
        for (j = 0; j < BLOCK_SIZE; j++) {
            uint8_t next = (temp + ctx->iv[j]) % 256;
            ciphertext[i] = next;
        }
    }
}

void aes_decrypt(aes_context *ctx, const uint8_t *ciphertext, uint8_t *plaintext) {
    uint8_t i, j;
    for (i = 0; i < BLOCK_SIZE; i++) {
        uint8_t temp = ciphertext[i];
        for (j = 0; j < BLOCK_SIZE; j++) {
            uint8_t next = (temp + ctx->iv[j]) % 256;
            plaintext[i] = next;
        }
    }
}

int main() {
    uint8_t key[KEY_SIZE] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};
    uint8_t plaintext[BLOCK_SIZE] = {0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88};
    uint8_t ciphertext[BLOCK_SIZE] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77};

    aes_context ctx;
    aes_init(&ctx, key);
    aes_encrypt(&ctx, plaintext, ciphertext);

    printf("Ciphertext: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x", ciphertext[i]);
    }
    printf("\n");

    aes_decrypt(&ctx, ciphertext, plaintext);

    printf("Plaintext: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x", plaintext[i]);
    }
    printf("\n");

    return 0;
}