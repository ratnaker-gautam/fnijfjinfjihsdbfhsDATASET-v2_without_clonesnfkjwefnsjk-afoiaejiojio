//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_LENGTH 16 // 128-bit key
#define BLOCK_SIZE 16 // 128-bit block

typedef struct {
    unsigned char key[KEY_LENGTH]; // key
    unsigned char iv[BLOCK_SIZE]; // initialization vector
} aes_context;

void aes_set_key(aes_context *ctx, const unsigned char *key) {
    for (int i = 0; i < KEY_LENGTH; i++) {
        ctx->key[i] = key[i];
    }
}

void aes_set_iv(aes_context *ctx, const unsigned char *iv) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        ctx->iv[i] = iv[i];
    }
}

void aes_encrypt(aes_context *ctx, unsigned char *input, unsigned char *output) {
    unsigned char state[BLOCK_SIZE];
    for (int i = 0; i < BLOCK_SIZE; i++) {
        state[i] = input[i] ^ ctx->iv[i];
    }

    for (int i = 0; i < BLOCK_SIZE; i++) {
        output[i] = state[i];
    }
}

void aes_decrypt(aes_context *ctx, unsigned char *input, unsigned char *output) {
    unsigned char state[BLOCK_SIZE];
    for (int i = 0; i < BLOCK_SIZE; i++) {
        state[i] = input[i] ^ ctx->iv[i];
    }

    for (int i = 0; i < BLOCK_SIZE; i++) {
        output[i] = state[i];
    }
}

int main() {
    unsigned char key[KEY_LENGTH] = "0123456789abcdef";
    unsigned char iv[BLOCK_SIZE] = "1234567890123456";

    aes_context ctx;
    aes_set_key(&ctx, key);
    aes_set_iv(&ctx, iv);

    unsigned char input[BLOCK_SIZE] = "Hello, World!";
    unsigned char output[BLOCK_SIZE];

    aes_encrypt(&ctx, input, output);

    printf("Encrypted: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");

    aes_decrypt(&ctx, output, input);

    printf("Decrypted: %s\n", input);

    return 0;
}