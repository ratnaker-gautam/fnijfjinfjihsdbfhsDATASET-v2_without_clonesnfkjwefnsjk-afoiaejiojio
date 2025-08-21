//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define HASH_SIZE 32  // Size of the SHA256 hash in bytes
#define BLOCK_SIZE 64 // Block size for SHA256

typedef struct {
    uint32_t state[8]; // State variables to store intermediate hash values
    uint64_t bit_count; // Total number of bits processed
    uint8_t buffer[BLOCK_SIZE]; // Buffer for storing input data blocks
    size_t buffer_size; // Current size of the buffer
} SHA256_CTX;

// Function prototypes
void sha256_init(SHA256_CTX *ctx);
void sha256_update(SHA256_CTX *ctx, const uint8_t *data, size_t len);
void sha256_final(SHA256_CTX *ctx, uint8_t hash[HASH_SIZE]);
static void sha256_transform(SHA256_CTX *ctx, const uint8_t data[BLOCK_SIZE]);
static void sha256_pad(SHA256_CTX *ctx);
static void sha256_get_hash(SHA256_CTX *ctx, uint8_t hash[HASH_SIZE]);

// Constants used in SHA256 algorithm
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
    0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819,
    0xd6990624, 0xf40e3585, 0x106aa070, 0x19a4c116,
    0x1e376c48, 0x2748774c, 0x34b0bcb5, 0x391c0cb3,
    0x4ed8aa11, 0x5b9cca4f, 0x682e6ff3, 0x748f82ee,
    0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa,
    0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

// Initialize the SHA256 context
void sha256_init(SHA256_CTX *ctx) {
    ctx->bit_count = 0;
    ctx->buffer_size = 0;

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
void sha256_update(SHA256_CTX *ctx, const uint8_t *data, size_t len) {
    ctx->bit_count += len * 8;
    size_t remaining = BLOCK_SIZE - ctx->buffer_size;

    if (len >= remaining) {
        if (ctx->buffer_size > 0) {
            memcpy(ctx->buffer + ctx->buffer_size, data, remaining);
            sha256_transform(ctx, ctx->buffer);
            ctx->buffer_size = 0;
            data += remaining;
            len -= remaining;
        }

        while (len >= BLOCK_SIZE) {
            sha256_transform(ctx, data);
            data += BLOCK_SIZE;
            len -= BLOCK_SIZE;
        }
    }

    memcpy(ctx->buffer + ctx->buffer_size, data, len);
    ctx->buffer_size += len;
}

// Finalize the hash and output the result
void sha256_final(SHA256_CTX *ctx, uint8_t hash[HASH_SIZE]) {
    sha256_pad(ctx);
    sha256_get_hash(ctx, hash);
}

// SHA256 transformation on a single block
static void sha256_transform(SHA256_CTX *ctx, const uint8_t data[BLOCK_SIZE]) {
    uint32_t w[64];
    for (size_t i = 0; i < 16; i++) {
        w[i] = (data[i * 4] << 24) | (data[i * 4 + 1] << 16) |
               (data[i * 4 + 2] << 8) | (data[i * 4 + 3]);
    }
    for (size_t i = 16; i < 64; i++) {
        uint32_t s0 = (w[i - 15] >> 7) | (w[i - 15] << (32 - 7));
        s0 ^= (w[i - 15] >> 18) | (w[i - 15] << (32 - 18));
        s0 ^= (w[i - 15] >> 3);
        uint32_t s1 = (w[i - 2] >> 17) | (w[i - 2] << (32 - 17));
        s1 ^= (w[i - 2] >> 19) | (w[i - 2] << (32 - 19));
        s1 ^= (w[i - 2] >> 10);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }

    uint32_t a = ctx->state[0];
    uint32_t b = ctx->state[1];
    uint32_t c = ctx->state[2];
    uint32_t d = ctx->state[3];
    uint32_t e = ctx->state[4];
    uint32_t f = ctx->state[5];
    uint32_t g = ctx->state[6];
    uint32_t h = ctx->state[7];

    for (size_t i = 0; i < 64; i++) {
        uint32_t S1 = (e >> 6) | (e << (32 - 6));
        S1 ^= (e >> 11) | (e << (32 - 11));
        S1 ^= (e >> 25) | (e << (32 - 25));
        uint32_t ch = (e & f) ^ (~e & g);
        uint32_t temp1 = h + S1 + ch + k[i] + w[i];
        uint32_t S0 = (a >> 2) | (a << (32 - 2));
        S0 ^= (a >> 13) | (a << (32 - 13));
        S0 ^= (a >> 22) | (a << (32 - 22));
        uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
        uint32_t temp2 = S0 + maj;

        h = g;
        g = f;
        f = e;
        e = d + temp1;
        d = c;
        c = b;
        b = a;
        a = temp1 + temp2;
    }

    ctx->state[0] += a;
    ctx->state[1] += b;
    ctx->state[2] += c;
    ctx->state[3] += d;
    ctx->state[4] += e;
    ctx->state[5] += f;
    ctx->state[6] += g;
    ctx->state[7] += h;
}

// Pad the input before finalizing the hash
static void sha256_pad(SHA256_CTX *ctx) {
    ctx->buffer[ctx->buffer_size++] = 0x80; // Append a '1' bit
    if (ctx->buffer_size > BLOCK_SIZE - 8) {
        memset(ctx->buffer + ctx->buffer_size, 0, BLOCK_SIZE - ctx->buffer_size);
        sha256_transform(ctx, ctx->buffer);
        ctx->buffer_size = 0;
    }
    memset(ctx->buffer + ctx->buffer_size, 0, BLOCK_SIZE - 8 - ctx->buffer_size);

    // Encode bit count
    for (int i = 0; i < 8; i++) {
        ctx->buffer[BLOCK_SIZE - 1 - i] = (ctx->bit_count >> (8 * i)) & 0xff;
    }

    sha256_transform(ctx, ctx->buffer);
}

// Get the final hash result
static void sha256_get_hash(SHA256_CTX *ctx, uint8_t hash[HASH_SIZE]) {
    for (int i = 0; i < 8; i++) {
        hash[i * 4] = (ctx->state[i] >> 24) & 0xff;
        hash[i * 4 + 1] = (ctx->state[i] >> 16) & 0xff;
        hash[i * 4 + 2] = (ctx->state[i] >> 8) & 0xff;
        hash[i * 4 + 3] = ctx->state[i] & 0xff;
    }
}

// Main function to demonstrate the SHA256 implementation
int main() {
    SHA256_CTX ctx;
    uint8_t hash[HASH_SIZE];
    const char *input = "Hello, World! This is a SHA256 hash demo.";
    
    sha256_init(&ctx);
    sha256_update(&ctx, (const uint8_t *)input, strlen(input));
    sha256_final(&ctx, hash);

    printf("Input: %s\n", input);
    printf("SHA256 Hash: ");
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");

    return 0;
}