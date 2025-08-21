//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: funny
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_KEY_SIZE 100
#define MAX_BLOCK_SIZE 16

typedef struct {
    char key[MAX_KEY_SIZE];
    int key_size;
    char iv[MAX_KEY_SIZE];
    int iv_size;
} encryption_context;

void generate_random_key(char* key, int key_size) {
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 256;
    }
}

void generate_random_iv(char* iv, int iv_size) {
    for (int i = 0; i < iv_size; i++) {
        iv[i] = rand() % 256;
    }
}

void encrypt_data(char* data, int data_size, encryption_context* ctx) {
    int key_size = ctx->key_size;
    int iv_size = ctx->iv_size;

    char* key = (char*) malloc(key_size);
    char* iv = (char*) malloc(iv_size);

    generate_random_key(key, key_size);
    generate_random_iv(iv, iv_size);

    memcpy(ctx->key, key, key_size);
    memcpy(ctx->iv, iv, iv_size);

    int block_size = data_size / key_size;

    for (int i = 0; i < block_size; i++) {
        for (int j = 0; j < key_size; j++) {
            data[i * key_size + j] ^= ctx->key[j];
        }
    }

    free(key);
    free(iv);
}

void decrypt_data(char* data, int data_size, encryption_context* ctx) {
    int key_size = ctx->key_size;

    for (int i = 0; i < data_size; i++) {
        data[i] ^= ctx->key[i % key_size];
    }
}

int main() {
    encryption_context ctx;
    ctx.key_size = 16;
    ctx.iv_size = 16;

    generate_random_key(ctx.key, ctx.key_size);
    generate_random_iv(ctx.iv, ctx.iv_size);

    char* data = "Hello, world!";
    int data_size = strlen(data);

    encrypt_data(data, data_size, &ctx);
    printf("Encrypted data: %s\n", data);

    decrypt_data(data, data_size, &ctx);
    printf("Decrypted data: %s\n", data);

    return 0;
}