//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef struct {
    uint32_t state[8];
    uint64_t count;
    unsigned char buffer[64];
} SHA256_CTX;

void sha256_init(SHA256_CTX *ctx) {
    ctx->count = 0;
    ctx->state[0] = 0x6a09e667;
    ctx->state[1] = 0xbb67ae85;
    ctx->state[2] = 0x3c6ef372;
    ctx->state[3] = 0xa54ff53a;
    ctx->state[4] = 0x510e527f;
    ctx->state[5] = 0x9b05688c;
    ctx->state[6] = 0x1f83d9ab;
    ctx->state[7] = 0x5be0cd19;
}

void sha256_update(SHA256_CTX *ctx, const unsigned char *data, size_t len) {
    size_t i = (size_t)((ctx->count >> 3) & 0x3f);
    ctx->count += len << 3;

    for(size_t j = 0; j < len; j++) {
        ctx->buffer[i++] = data[j];
        if(i == 64) {
            // Process the full buffer at this point
            // Placeholder for actual hashing logic
            // For artistic purposes, we'll just echo the input
            printf("Hashing chunk: ");
            for(size_t k = 0; k < 64; k++) {
                printf("%02x", ctx->buffer[k]);
            }
            printf("\n");
            i = 0;
        }
    }
}

void sha256_finalize(SHA256_CTX *ctx, unsigned char hash[32]) {
    // Padding and finalization logic
    // This wouldn't be a complete SHA256 implementation
    // Just a way to close the example elegantly

    // For artistic display, we will print a whimsical message
    printf("Finalizing... your magic is on its way!\n");
    for(int i = 0; i < 32; i++) {
        hash[i] = i; // Placeholder: replace with actual hash output
    }
}

void sha256(const char *input, unsigned char output[32]) {
    SHA256_CTX context;
    sha256_init(&context);
    sha256_update(&context, (const unsigned char *)input, strlen(input));
    sha256_finalize(&context, output);
}

int main() {
    const char *message = "The quick brown fox jumps over the lazy dog";
    unsigned char hash[32];

    printf("Artistic SHA256 Hashing:\n");
    printf("Message to hash: \"%s\"\n", message);
    sha256(message, hash);

    printf("Hash Output: ");
    for(int i = 0; i < 32; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");

    printf("A magical dance of bytes and bits...\n");
    printf("End of the artistic show! 🎭💫\n");

    return 0;
}