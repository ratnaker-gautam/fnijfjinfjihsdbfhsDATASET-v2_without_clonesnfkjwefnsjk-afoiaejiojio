//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 32

typedef struct {
    unsigned char hash[HASH_SIZE];
    int hash_len;
} hash_ctx;

int hash_init(hash_ctx *ctx) {
    ctx->hash_len = 0;
    memset(ctx->hash, 0, HASH_SIZE);
    return 1;
}

int hash_update(hash_ctx *ctx, const unsigned char *data, int len) {
    int i;
    for (i = 0; i < len; ++i) {
        ctx->hash[ctx->hash_len % HASH_SIZE] ^= data[i];
        ctx->hash_len++;
    }
    return 1;
}

int hash_final(hash_ctx *ctx, unsigned char *hash) {
    int i;
    for (i = 0; i < HASH_SIZE; ++i) {
        hash[i] = ctx->hash[i];
    }
    ctx->hash_len = 0;
    return 1;
}

int main() {
    hash_ctx ctx;
    unsigned char hash[HASH_SIZE];
    int len;
    char *message = "Hello, world!";

    hash_init(&ctx);
    hash_update(&ctx, (unsigned char *)message, strlen(message));
    hash_final(&ctx, hash);

    printf("Hash: ");
    for (len = 0; len < HASH_SIZE; ++len) {
        printf("%02x", hash[len]);
    }
    printf("\n");

    return 0;
}