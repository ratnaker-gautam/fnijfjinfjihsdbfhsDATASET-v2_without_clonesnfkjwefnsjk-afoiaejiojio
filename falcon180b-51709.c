//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: Claude Shannon
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define HASH_LENGTH 32
#define BLOCK_SIZE 64

typedef struct {
    unsigned char data[BLOCK_SIZE];
    unsigned int length;
} block;

void hash_init(void *state) {
    block *ctx = (block *) state;
    memset(ctx->data, 0, BLOCK_SIZE);
    ctx->length = 0;
}

void hash_update(void *state, const void *data, size_t len) {
    block *ctx = (block *) state;
    const unsigned char *input = (const unsigned char *) data;
    while (len > 0) {
        if (ctx->length == BLOCK_SIZE) {
            hash_final(ctx);
        }
        size_t copy_len = (len > BLOCK_SIZE - ctx->length)? BLOCK_SIZE - ctx->length : len;
        memcpy(ctx->data + ctx->length, input, copy_len);
        ctx->length += copy_len;
        input += copy_len;
        len -= copy_len;
    }
}

void hash_final(void *state) {
    block *ctx = (block *) state;
    ctx->data[ctx->length] = 0x80;
    unsigned int pad_len = BLOCK_SIZE - ctx->length - 1;
    memset(ctx->data + ctx->length + 1, pad_len, pad_len);
    hash_update(state, "", 0);
    ctx->data[ctx->length + pad_len] = 0x80;
    hash_update(state, "", 0);
    ctx->data[ctx->length + pad_len + 1] = 0;
    ctx->length += pad_len + 2;
}

void hash_digest(void *state, unsigned char *digest) {
    block *ctx = (block *) state;
    for (int i = 0; i < HASH_LENGTH; i++) {
        sprintf(&digest[i*2], "%02x", ctx->data[i]);
    }
}

int main() {
    char *message = "The quick brown fox jumps over the lazy dog.";
    block ctx;
    hash_init(&ctx);
    hash_update(&ctx, message, strlen(message));
    unsigned char digest[HASH_LENGTH*2+1];
    hash_digest(&ctx, digest);
    printf("Message: %s\n", message);
    printf("Digest: ");
    for (int i = 0; i < HASH_LENGTH*2; i++) {
        printf("%02x", (int) digest[i]);
    }
    printf("\n");
    return 0;
}