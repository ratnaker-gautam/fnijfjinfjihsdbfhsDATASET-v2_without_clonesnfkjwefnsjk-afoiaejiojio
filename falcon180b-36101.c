//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 64 // 64 bytes hash size

typedef struct {
    unsigned char hash[HASH_SIZE]; // hash value
    int hash_len; // hash length
} hash_t;

// Initialize the hash context
void hash_init(hash_t *ctx) {
    memset(ctx->hash, 0, HASH_SIZE);
    ctx->hash_len = 0;
}

// Update the hash context with new data
void hash_update(hash_t *ctx, const unsigned char *data, int data_len) {
    int i;
    for (i = 0; i < data_len; i++) {
        ctx->hash[ctx->hash_len++] ^= data[i];
    }
}

// Finalize the hash and return the hash value
void hash_final(hash_t *ctx, unsigned char *digest) {
    int i;
    for (i = 0; i < HASH_SIZE; i++) {
        sprintf(&digest[i*2], "%02x", ctx->hash[i]);
    }
    ctx->hash_len = 0;
}

// Print the hash value in hex format
void hash_print(const unsigned char *digest) {
    int i;
    for (i = 0; i < HASH_SIZE; i++) {
        printf("%02x", digest[i]);
    }
    printf("\n");
}

int main() {
    hash_t ctx;
    unsigned char input[] = "Hello, world!";
    unsigned char digest[HASH_SIZE*2+1]; // hex format requires twice the size + 1 for null terminator

    hash_init(&ctx);
    hash_update(&ctx, input, strlen((char*)input));
    hash_final(&ctx, digest);

    printf("Input: %s\n", input);
    printf("Hash: ");
    hash_print(digest);

    return 0;
}