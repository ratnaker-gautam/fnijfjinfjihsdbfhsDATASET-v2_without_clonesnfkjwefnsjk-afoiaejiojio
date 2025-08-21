//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

typedef struct {
    unsigned char key[KEY_SIZE];
    unsigned char iv[BLOCK_SIZE];
} AES_CTR_ctx;

void AES_CTR_encrypt(unsigned char *data, int data_len, AES_CTR_ctx *ctx) {
    unsigned char keystream[data_len];
    int i;

    for (i = 0; i < data_len; i++) {
        keystream[i] = data[i] ^ ctx->iv[i % BLOCK_SIZE];
        ctx->iv[i % BLOCK_SIZE]++;
    }

    for (i = 0; i < data_len; i++) {
        data[i] = keystream[i];
    }
}

void AES_CTR_decrypt(unsigned char *data, int data_len, AES_CTR_ctx *ctx) {
    unsigned char keystream[data_len];
    int i;

    for (i = 0; i < data_len; i++) {
        keystream[i] = data[i] ^ ctx->iv[i % BLOCK_SIZE];
        ctx->iv[i % BLOCK_SIZE]--;
    }

    for (i = 0; i < data_len; i++) {
        data[i] = keystream[i];
    }
}

void AES_CTR_set_key(AES_CTR_ctx *ctx, unsigned char *key) {
    AES_set_encrypt_key(key, KEY_SIZE * 8, &ctx->key);
}

void AES_CTR_set_iv(AES_CTR_ctx *ctx, unsigned char *iv) {
    memcpy(ctx->iv, iv, BLOCK_SIZE);
}

int main() {
    unsigned char key[KEY_SIZE] = "ThisIsMySecretKey";
    unsigned char iv[BLOCK_SIZE] = "ThisIsMyIV";
    unsigned char plaintext[64] = "This is a secret message!";
    unsigned char ciphertext[64];
    AES_CTR_ctx ctx;

    AES_CTR_set_key(&ctx, key);
    AES_CTR_set_iv(&ctx, iv);

    AES_CTR_encrypt(plaintext, strlen((char *)plaintext), &ctx);

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: ");
    for (int i = 0; i < strlen((char *)plaintext); i++) {
        printf("%02X ", ciphertext[i]);
    }
    printf("\n");

    return 0;
}