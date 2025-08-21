//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define BLOCK_SIZE 64
#define DIGEST_SIZE 32
#define TOTAL_ROUNDS 64

// SHA-256 Constants
const uint32_t k[TOTAL_ROUNDS] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1,
    0x923f82a4, 0xab1c5ed5, 0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
    0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786,
    0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147,
    0x06ca6351, 0x14292967, 0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
    0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85, 0xa2bfe8a1, 0xa81a664b,
    0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c48, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa17,
    0x5b9cca4f, 0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
    0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

// Rotate right macro
#define ROTR(x, n) (((x) >> (n)) | ((x) << (32 - (n))))

// SHA-256 structure
typedef struct {
    uint32_t h[8];
    uint64_t total_len;
    uint8_t block[BLOCK_SIZE];
    int block_used;
} sha256_context;

// Initialize SHA-256 context
void sha256_init(sha256_context *ctx) {
    ctx->total_len = 0;
    ctx->block_used = 0;

    ctx->h[0] = 0x6a09e667;
    ctx->h[1] = 0xbb67ae85;
    ctx->h[2] = 0x3c6ef372;
    ctx->h[3] = 0xa54ff53a;
    ctx->h[4] = 0x510e527f;
    ctx->h[5] = 0x9b05688c;
    ctx->h[6] = 0x1f83d9ab;
    ctx->h[7] = 0x5be0cd19;
}

// Process a single block of data
void sha256_transform(sha256_context *ctx) {
    uint32_t w[64];
    for (int i = 0; i < 16; i++) {
        w[i] = (ctx->block[i * 4] << 24) | (ctx->block[i * 4 + 1] << 16) |
               (ctx->block[i * 4 + 2] << 8) | (ctx->block[i * 4 + 3]);
    }
    for (int i = 16; i < 64; i++) {
        w[i] = w[i - 16] + (ROTR(w[i - 15], 7) ^ ROTR(w[i - 15], 18) ^ (w[i - 15] >> 3)) +
               w[i - 7] + (ROTR(w[i - 2], 17) ^ ROTR(w[i - 2], 19) ^ (w[i - 2] >> 10));
    }

    uint32_t a = ctx->h[0];
    uint32_t b = ctx->h[1];
    uint32_t c = ctx->h[2];
    uint32_t d = ctx->h[3];
    uint32_t e = ctx->h[4];
    uint32_t f = ctx->h[5];
    uint32_t g = ctx->h[6];
    uint32_t h = ctx->h[7];

    for (int i = 0; i < TOTAL_ROUNDS; i++) {
        uint32_t t1 = h + (ROTR(e, 6) ^ ROTR(e, 11) ^ ROTR(e, 25)) +
                      ((e & f) ^ (~e & g)) + k[i] + w[i];
        uint32_t t2 = (ROTR(a, 2) ^ ROTR(a, 13) ^ ROTR(a, 22)) +
                      ((a & b) ^ (a & c) ^ (b & c));

        h = g;
        g = f;
        f = e;
        e = d + t1;
        d = c;
        c = b;
        b = a;
        a = t1 + t2;
    }

    ctx->h[0] += a;
    ctx->h[1] += b;
    ctx->h[2] += c;
    ctx->h[3] += d;
    ctx->h[4] += e;
    ctx->h[5] += f;
    ctx->h[6] += g;
    ctx->h[7] += h;
}

// Update the SHA-256 context with new data
void sha256_update(sha256_context *ctx, const uint8_t *data, size_t len) {
    for (size_t i = 0; i < len; i++) {
        ctx->block[ctx->block_used++] = data[i];
        if (ctx->block_used == BLOCK_SIZE) {
            sha256_transform(ctx);
            ctx->total_len += BLOCK_SIZE * 8;
            ctx->block_used = 0;
        }
    }
}

// Finalize the SHA-256 hashing process
void sha256_final(sha256_context *ctx, uint8_t *hash) {
    ctx->total_len += ctx->block_used * 8;

    ctx->block[ctx->block_used++] = 0x80; // Append a '1' bit
    if (ctx->block_used > 56) {
        while (ctx->block_used < BLOCK_SIZE) {
            ctx->block[ctx->block_used++] = 0;
        }
        sha256_transform(ctx);
        ctx->block_used = 0;
    }
    while (ctx->block_used < 56) {
        ctx->block[ctx->block_used++] = 0;
    }

    for (int i = 0; i < 8; i++) {
        ctx->block[56 + i] = (ctx->total_len >> (56 - i * 8)) & 0xff;
    }
    sha256_transform(ctx);

    for (int i = 0; i < 8; i++) {
        hash[i * 4]     = (ctx->h[i] >> 24) & 0xff;
        hash[i * 4 + 1] = (ctx->h[i] >> 16) & 0xff;
        hash[i * 4 + 2] = (ctx->h[i] >> 8) & 0xff;
        hash[i * 4 + 3] = (ctx->h[i]) & 0xff;
    }
}

// Function to convert hash to hex string
void hash_to_hex(const uint8_t *hash, char *output) {
    for (int i = 0; i < DIGEST_SIZE; i++) {
        sprintf(output + (i * 2), "%02x", hash[i]);
    }
}

// Main function to demonstrate the SHA-256 hash
int main() {
    sha256_context ctx;
    sha256_init(&ctx);

    char message[] = "Brave new world! This is a message to hash.";
    uint8_t hash[DIGEST_SIZE];
    char hash_hex[DIGEST_SIZE * 2 + 1];
    printf("Message: %s\n", message);
    
    sha256_update(&ctx, (uint8_t *)message, strlen(message));
    sha256_final(&ctx, hash);
    
    hash_to_hex(hash, hash_hex);
    hash_hex[DIGEST_SIZE * 2] = 0; // Null-terminate the string

    printf("SHA-256 Hash: %s\n", hash_hex);
    return 0;
}