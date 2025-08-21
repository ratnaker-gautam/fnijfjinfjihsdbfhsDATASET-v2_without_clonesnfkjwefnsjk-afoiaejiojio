//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define BLOCK_SIZE 64
#define HASH_SIZE 32

typedef struct {
    uint8_t state[HASH_SIZE];
    uint64_t count;
    uint8_t buffer[BLOCK_SIZE];
} SHA256_CTX;

// Function declarations
void SHA256_Init(SHA256_CTX *ctx);
void SHA256_Update(SHA256_CTX *ctx, const uint8_t *data, size_t len);
void SHA256_Final(SHA256_CTX *ctx, uint8_t hash[HASH_SIZE]);
static void SHA256_Transform(SHA256_CTX *ctx, const uint8_t *data);
static void SHA256_Pad(SHA256_CTX *ctx);

// Constants defined in the SHA256 standard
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
    0x19b4c788, 0x1e376c08, 0x2748774c, 0x34b0bcb5,
    0x391c0cb3, 0x4ed8aa11, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
    0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

// Right rotation function
static inline uint32_t rotr(uint32_t x, uint32_t n) {
    return (x >> n) | (x << (32 - n));
}

// Initialize the SHA256 context
void SHA256_Init(SHA256_CTX *ctx) {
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

// SHA256 update function
void SHA256_Update(SHA256_CTX *ctx, const uint8_t *data, size_t len) {
    ctx->count += len;
    size_t buffer_offset = ctx->count % BLOCK_SIZE;

    // Process any full blocks that can be formed
    size_t i;
    if (buffer_offset > 0) {
        size_t space_in_buffer = BLOCK_SIZE - buffer_offset;
        if (len < space_in_buffer) {
            memcpy(ctx->buffer + buffer_offset, data, len);
            return;
        }
        memcpy(ctx->buffer + buffer_offset, data, space_in_buffer);
        SHA256_Transform(ctx, ctx->buffer);
        data += space_in_buffer;
        len -= space_in_buffer;
    }

    // Process all remaining full blocks
    for (i = 0; i + BLOCK_SIZE <= len; i += BLOCK_SIZE) {
        SHA256_Transform(ctx, data + i);
    }

    // Save remaining bytes to buffer
    memcpy(ctx->buffer, data + i, len - i);
}

// Finalize the hash computation
void SHA256_Final(SHA256_CTX *ctx, uint8_t hash[HASH_SIZE]) {
    SHA256_Pad(ctx);
    for (int i = 0; i < 8; i++) {
        hash[i * 4]     = (ctx->state[i] >> 24) & 0xff;
        hash[i * 4 + 1] = (ctx->state[i] >> 16) & 0xff;
        hash[i * 4 + 2] = (ctx->state[i] >> 8) & 0xff;
        hash[i * 4 + 3] = (ctx->state[i]) & 0xff;
    }
}

// Padding method
static void SHA256_Pad(SHA256_CTX *ctx) {
    size_t buffer_offset = ctx->count % BLOCK_SIZE;
    ctx->buffer[buffer_offset++] = 0x80;

    if (buffer_offset > BLOCK_SIZE - 8) {
        memset(ctx->buffer + buffer_offset, 0, BLOCK_SIZE - buffer_offset);
        SHA256_Transform(ctx, ctx->buffer);
        buffer_offset = 0;
    }

    memset(ctx->buffer + buffer_offset, 0, BLOCK_SIZE - 8 - buffer_offset);

    uint64_t bit_count = ctx->count * 8;
    // Store the length of the input in bits
    ctx->buffer[BLOCK_SIZE - 8] = (bit_count >> 56) & 0xff;
    ctx->buffer[BLOCK_SIZE - 7] = (bit_count >> 48) & 0xff;
    ctx->buffer[BLOCK_SIZE - 6] = (bit_count >> 40) & 0xff;
    ctx->buffer[BLOCK_SIZE - 5] = (bit_count >> 32) & 0xff;
    ctx->buffer[BLOCK_SIZE - 4] = (bit_count >> 24) & 0xff;
    ctx->buffer[BLOCK_SIZE - 3] = (bit_count >> 16) & 0xff;
    ctx->buffer[BLOCK_SIZE - 2] = (bit_count >> 8) & 0xff;
    ctx->buffer[BLOCK_SIZE - 1] = (bit_count) & 0xff;

    SHA256_Transform(ctx, ctx->buffer);
}

// The hash transformation function
static void SHA256_Transform(SHA256_CTX *ctx, const uint8_t *data) {
    uint32_t a, b, c, d, e, f, g, h;
    uint32_t w[64];
    
    for (int i = 0; i < 16; i++) {
        w[i] = (data[i * 4] << 24) | (data[i * 4 + 1] << 16) | 
               (data[i * 4 + 2] << 8) | (data[i * 4 + 3]);
    }

    for (int i = 16; i < 64; i++) {
        w[i] = w[i - 16] + (rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ (w[i - 15] >> 3)) +
                  w[i - 7] + (rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ (w[i - 2] >> 10));
    }

    a = ctx->state[0]; b = ctx->state[1];
    c = ctx->state[2]; d = ctx->state[3];
    e = ctx->state[4]; f = ctx->state[5];
    g = ctx->state[6]; h = ctx->state[7];

    for (int i = 0; i < 64; i++) {
        uint32_t t1 = h + (rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25)) +
                      ((e & f) ^ (~e & g)) + k[i] + w[i];
        uint32_t t2 = (rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22)) +
                      ((a & b) ^ (a & c) ^ (b & c));

        h = g; g = f; f = e; e = d + t1;
        d = c; c = b; b = a; a = t1 + t2;
    }

    ctx->state[0] += a; ctx->state[1] += b;
    ctx->state[2] += c; ctx->state[3] += d;
    ctx->state[4] += e; ctx->state[5] += f;
    ctx->state[6] += g; ctx->state[7] += h;
}

// Main function for testing
int main() {
    SHA256_CTX ctx;
    uint8_t hash[HASH_SIZE];
    const char *input = "Hello, world!";
    
    SHA256_Init(&ctx);
    SHA256_Update(&ctx, (const uint8_t *)input, strlen(input));
    SHA256_Final(&ctx, hash);

    printf("SHA256(\"%s\") = ", input);
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");

    return 0;
}