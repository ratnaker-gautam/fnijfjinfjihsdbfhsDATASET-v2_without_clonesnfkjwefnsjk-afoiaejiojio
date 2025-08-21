//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define BLOCK_SIZE 64   // Size of the input block (in bytes)
#define HASH_SIZE 32    // Size of the hash output (in bytes)
#define ROTATE_LEFT(x, n) ((x << n) | (x >> (32 - n)))

typedef struct {
    uint32_t state[8];
    uint64_t bit_length;
    uint8_t buffer[BLOCK_SIZE];
} SHA256_CTX;

// SHA256 Constants
static const uint32_t k[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
    0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
    0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
    0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7,
    0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
    0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
    0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19b4c79c, 0x1e376c48, 0x2748774c, 0x34b0bcb5,
    0x391c0cb3, 0x4ed8aa5e, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
    0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

// Function to initialize SHA256 context
void sha256_init(SHA256_CTX *ctx) {
    ctx->state[0] = 0x6a09e667;
    ctx->state[1] = 0xbb67ae85;
    ctx->state[2] = 0x3c6ef372;
    ctx->state[3] = 0xa54ff53a;
    ctx->state[4] = 0x510e527f;
    ctx->state[5] = 0x9b05688c;
    ctx->state[6] = 0x1f83d9ab;
    ctx->state[7] = 0x5be0cd19;
    ctx->bit_length = 0;
    memset(ctx->buffer, 0, BLOCK_SIZE);
}

// Function to preprocess the data for SHA256
void sha256_preprocess(SHA256_CTX *ctx, const uint8_t *data, size_t len) {
    size_t i, j;

    j = ctx->bit_length / 8 % BLOCK_SIZE;
    ctx->bit_length += len * 8;
    for (i = 0; i < len; i++) {
        ctx->buffer[j++] = data[i];
        if (j == BLOCK_SIZE) {
            // Process the block
            // ... (handle block processing here)
            j = 0; 
        }
    }
}

// Function to finalize and produce the hash
void sha256_finalize(SHA256_CTX *ctx, uint8_t *hash) {
    // Padding and processing of remaining data
    // ... (handle finalization here)

    // Store the hash output
    for (int i = 0; i < 8; i++) {
        hash[i * 4 + 0] = (ctx->state[i] >> 24) & 0xff;
        hash[i * 4 + 1] = (ctx->state[i] >> 16) & 0xff;
        hash[i * 4 + 2] = (ctx->state[i] >> 8) & 0xff;
        hash[i * 4 + 3] = (ctx->state[i] >> 0) & 0xff;
    }
}

// Main function for testing the SHA256 implementation
int main() {
    SHA256_CTX ctx;
    uint8_t hash[HASH_SIZE];
    const char *input = "This is a test input for SHA256 hashing.";
    
    sha256_init(&ctx);
    sha256_preprocess(&ctx, (const uint8_t *)input, strlen(input));
    sha256_finalize(&ctx, hash);

    printf("SHA256 hash of '%s': ", input);
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");

    return 0;
}