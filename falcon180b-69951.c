//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

#define HASH_SIZE 64
#define BLOCK_SIZE 64
#define MAX_DATA_SIZE (HASH_SIZE / BLOCK_SIZE)

typedef struct {
    unsigned char data[MAX_DATA_SIZE];
    int size;
} HashContext;

void hash_init(HashContext *ctx) {
    ctx->size = 0;
    memset(ctx->data, 0, MAX_DATA_SIZE);
}

void hash_update(HashContext *ctx, const unsigned char *data, int size) {
    int i;
    for (i = 0; i < size; i++) {
        ctx->data[ctx->size] = data[i];
        ctx->size++;
        if (ctx->size == MAX_DATA_SIZE) {
            hash_final(ctx);
        }
    }
}

void hash_final(HashContext *ctx) {
    unsigned char padding = 0x80;
    ctx->data[ctx->size] = padding;
    ctx->size++;
    while (ctx->size % BLOCK_SIZE!= 0) {
        ctx->data[ctx->size] = 0;
        ctx->size++;
    }
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, ctx->data, ctx->size);
    SHA256_Final(ctx->data, &sha256);
    ctx->size = 0;
}

void hash_to_hex(HashContext *ctx, char *hex) {
    int i;
    for (i = 0; i < HASH_SIZE; i++) {
        sprintf(&hex[i * 2], "%02x", ctx->data[i]);
    }
}

int main() {
    HashContext ctx;
    hash_init(&ctx);
    const char *message = "This is a test message";
    hash_update(&ctx, (unsigned char *)message, strlen(message));
    unsigned char hash[HASH_SIZE];
    hash_final(&ctx);
    hash_to_hex(&ctx, (char *)hash);
    printf("SHA-256 hash: %s\n", hash);
    return 0;
}