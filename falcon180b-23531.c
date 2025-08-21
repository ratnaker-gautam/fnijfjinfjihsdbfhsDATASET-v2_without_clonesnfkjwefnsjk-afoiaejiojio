//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

#define HASH_SIZE 64
#define BLOCK_SIZE 64

typedef struct {
    unsigned char data[BLOCK_SIZE];
    int len;
} block;

void hash_init(SHA256_CTX *ctx) {
    SHA256_Init(ctx);
}

void hash_update(SHA256_CTX *ctx, block *block) {
    SHA256_Update(ctx, block->data, block->len);
}

void hash_final(SHA256_CTX *ctx, unsigned char *hash) {
    SHA256_Final(hash, ctx);
}

int hash_block(SHA256_CTX *ctx, block *block) {
    if (block->len == 0) {
        return 0;
    }
    hash_update(ctx, block);
    return 1;
}

void hash_data(SHA256_CTX *ctx, unsigned char *data, int len) {
    block block;
    int i, j;

    for (i = 0; i < len; i += BLOCK_SIZE) {
        j = (i + BLOCK_SIZE > len)? len - i : BLOCK_SIZE;
        block.len = j;
        memcpy(block.data, data + i, j);
        hash_block(ctx, &block);
    }
}

int main() {
    SHA256_CTX ctx;
    unsigned char hash[HASH_SIZE];
    char *message = "This is a secret message";
    int len = strlen(message);

    hash_init(&ctx);
    hash_data(&ctx, (unsigned char *)message, len);
    hash_final(&ctx, hash);

    printf("SHA-256 hash of message: ");
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");

    return 0;
}