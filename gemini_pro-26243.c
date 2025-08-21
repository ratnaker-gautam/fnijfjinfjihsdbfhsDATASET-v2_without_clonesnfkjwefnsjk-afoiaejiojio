//GEMINI-pro DATASET v1.0 Category: Modern Encryption ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#define NUM_ROUNDS 10

typedef struct {
    uint32_t s[256];
    uint32_t t[256];
} rc4_ctx;

void rc4_init(rc4_ctx *ctx, const uint8_t *key, size_t key_len) {
    uint8_t j = 0;
    uint8_t k = 0;
    uint8_t tmp;

    for (uint8_t i = 0; i < 256; i++) {
        ctx->s[i] = i;
        ctx->t[i] = key[i % key_len];
    }

    for (uint8_t i = 0; i < 256; i++) {
        j = (j + ctx->s[i] + ctx->t[i]) & 0xFF;
        tmp = ctx->s[i];
        ctx->s[i] = ctx->s[j];
        ctx->s[j] = tmp;
    }
}

void rc4_encrypt(rc4_ctx *ctx, uint8_t *plaintext, size_t plaintext_len, uint8_t *ciphertext) {
    uint8_t i = 0;
    uint8_t j = 0;
    uint8_t k = 0;
    uint8_t tmp;

    for (size_t m = 0; m < plaintext_len; m++) {
        i = (i + 1) & 0xFF;
        j = (j + ctx->s[i]) & 0xFF;
        tmp = ctx->s[i];
        ctx->s[i] = ctx->s[j];
        ctx->s[j] = tmp;
        k = ctx->s[(ctx->s[i] + ctx->s[j]) & 0xFF];
        ciphertext[m] = plaintext[m] ^ k;
    }
}

void rc4_decrypt(rc4_ctx *ctx, uint8_t *ciphertext, size_t ciphertext_len, uint8_t *plaintext) {
    rc4_encrypt(ctx, ciphertext, ciphertext_len, plaintext);
}

void print_hex(const uint8_t *data, size_t data_len) {
    for (size_t i = 0; i < data_len; i++) {
        printf("%02X", data[i]);
    }
    printf("\n");
}

int main(void) {
    const char *plaintext = "The quick brown fox jumped over the lazy dog.";
    size_t plaintext_len = strlen(plaintext);

    uint8_t key[] = "Secret key";
    size_t key_len = strlen((const char *)key);

    rc4_ctx ctx;
    rc4_init(&ctx, key, key_len);

    uint8_t ciphertext[plaintext_len];
    rc4_encrypt(&ctx, (uint8_t *)plaintext, plaintext_len, ciphertext);

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: ");
    print_hex(ciphertext, plaintext_len);

    uint8_t decryptedtext[plaintext_len];
    rc4_decrypt(&ctx, ciphertext, plaintext_len, decryptedtext);

    printf("Decryptedtext: %s\n", decryptedtext);

    return 0;
}