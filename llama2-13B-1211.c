//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: rigorous
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
    uint8_t key[KEY_SIZE];
    uint8_t iv[BLOCK_SIZE];
} context;

void init_context(context *ctx) {
    uint8_t i;
    for (i = 0; i < KEY_SIZE; i++) {
        ctx->key[i] = (uint8_t)rand() & 0xFF;
    }
    for (i = 0; i < BLOCK_SIZE; i++) {
        ctx->iv[i] = (uint8_t)rand() & 0xFF;
    }
}

void encrypt(context *ctx, uint8_t *plaintext, uint8_t *ciphertext) {
    uint8_t i, j;
    for (i = 0; i < MAX_MESSAGE_LENGTH; i += BLOCK_SIZE) {
        j = i + BLOCK_SIZE - 1;
        if (j >= MAX_MESSAGE_LENGTH) {
            j = MAX_MESSAGE_LENGTH - 1;
        }
        encrypt_block(ctx, plaintext + i, ciphertext + i, j - i);
    }
}

void decrypt(context *ctx, uint8_t *ciphertext, uint8_t *plaintext) {
    uint8_t i, j;
    for (i = 0; i < MAX_MESSAGE_LENGTH; i += BLOCK_SIZE) {
        j = i + BLOCK_SIZE - 1;
        if (j >= MAX_MESSAGE_LENGTH) {
            j = MAX_MESSAGE_LENGTH - 1;
        }
        decrypt_block(ctx, ciphertext + i, plaintext + i, j - i);
    }
}

void encrypt_block(context *ctx, uint8_t *plaintext, uint8_t *ciphertext, uint8_t length) {
    uint8_t i, j, temp;
    for (i = 0; i < length; i++) {
        temp = plaintext[i] ^ ctx->key[i % KEY_SIZE];
        for (j = 0; j < BLOCK_SIZE; j++) {
            ciphertext[i + j] = (temp >> j) & 0x01;
        }
    }
}

void decrypt_block(context *ctx, uint8_t *ciphertext, uint8_t *plaintext, uint8_t length) {
    uint8_t i, j, temp;
    for (i = 0; i < length; i++) {
        temp = ciphertext[i] ^ ctx->key[i % KEY_SIZE];
        for (j = 0; j < BLOCK_SIZE; j++) {
            plaintext[i + j] = (temp >> j) & 0x01;
        }
    }
}

int main() {
    context ctx;
    uint8_t plaintext[MAX_MESSAGE_LENGTH];
    uint8_t ciphertext[MAX_MESSAGE_LENGTH];

    init_context(&ctx);
    for (int i = 0; i < 10; i++) {
        uint8_t message_length = rand() % MAX_MESSAGE_LENGTH + 1;
        for (int j = 0; j < message_length; j++) {
            plaintext[j] = (uint8_t)rand() & 0xFF;
        }
        encrypt(&ctx, plaintext, ciphertext);
        printf("Encrypted message: ");
        for (int j = 0; j < message_length; j++) {
            printf("%02x", ciphertext[j]);
        }
        printf("\n");
    }

    return 0;
}