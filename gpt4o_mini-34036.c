//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

// Constants for SHA-256
#define SHA256_BLOCK_SIZE 32
#define SHA256_ROUNDS 64
#define SHA256_H0 0x6a09e667
#define SHA256_H1 0xbb67ae85
#define SHA256_H2 0x3c6ef372
#define SHA256_H3 0xa54ff53a
#define SHA256_H4 0x510e527f
#define SHA256_H5 0x9b05688c
#define SHA256_H6 0x1f83d9ab
#define SHA256_H7 0x5be0cd19

typedef struct {
    uint32_t h[8];
    uint64_t total_length;
    uint8_t block[64];
    size_t block_index;
} SHA256_CTX;

static const uint32_t k[SHA256_ROUNDS] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
    0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5edf,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
    0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
    0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7,
    0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6cf7, 0x53380d13,
    0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
    0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c48, 0x2748774c, 0x34b0bcb5,
    0x391c0cb3, 0x4ed8aa11, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
    0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

void sha256_init(SHA256_CTX* ctx) {
    ctx->h[0] = SHA256_H0;
    ctx->h[1] = SHA256_H1;
    ctx->h[2] = SHA256_H2;
    ctx->h[3] = SHA256_H3;
    ctx->h[4] = SHA256_H4;
    ctx->h[5] = SHA256_H5;
    ctx->h[6] = SHA256_H6;
    ctx->h[7] = SHA256_H7;
    ctx->total_length = 0;
    ctx->block_index = 0;
}

static void sha256_transform(SHA256_CTX* ctx) {
    uint32_t w[SHA256_ROUNDS];
    for (size_t i = 0; i < 16; i++) {
        w[i] = (ctx->block[i * 4] << 24) | (ctx->block[i * 4 + 1] << 16) |
               (ctx->block[i * 4 + 2] << 8) | (ctx->block[i * 4 + 3]);
    }
    for (size_t i = 16; i < SHA256_ROUNDS; i++) {
        uint32_t s0 = (w[i - 15] >> 7) | (w[i - 15] << (32 - 7));
        s0 ^= (w[i - 15] >> 18) | (w[i - 15] << (32 - 18));
        s0 ^= (w[i - 15] >> 3);
        uint32_t s1 = (w[i - 2] >> 17) | (w[i - 2] << (32 - 17));
        s1 ^= (w[i - 2] >> 19) | (w[i - 2] << (32 - 19));
        s1 ^= (w[i - 2] >> 10);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }

    uint32_t a = ctx->h[0];
    uint32_t b = ctx->h[1];
    uint32_t c = ctx->h[2];
    uint32_t d = ctx->h[3];
    uint32_t e = ctx->h[4];
    uint32_t f = ctx->h[5];
    uint32_t g = ctx->h[6];
    uint32_t h = ctx->h[7];

    for (size_t i = 0; i < SHA256_ROUNDS; i++) {
        uint32_t s0 = (a >> 2) | (a << (32 - 2));
        s0 ^= (a >> 13) | (a << (32 - 13));
        s0 ^= (a >> 22) | (a << (32 - 22));
        uint32_t t2 = s0 + ((a & b) ^ (a & c) ^ (b & c));
        uint32_t s1 = (e >> 6) | (e << (32 - 6));
        s1 ^= (e >> 11) | (e << (32 - 11));
        s1 ^= (e >> 25) | (e << (32 - 25));
        uint32_t t1 = h + s1 + ((e & f) ^ (~e & g)) + k[i] + w[i];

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

void sha256_update(SHA256_CTX* ctx, const uint8_t* data, size_t len) {
    for (size_t i = 0; i < len; i++) {
        ctx->block[ctx->block_index++] = data[i];
        ctx->total_length += 8;
        if (ctx->block_index == 64) {
            sha256_transform(ctx);
            ctx->block_index = 0;
        }
    }
}

void sha256_final(SHA256_CTX* ctx, uint8_t hash[SHA256_BLOCK_SIZE]) {
    ctx->block[ctx->block_index++] = 0x80; // Append a single '1' bit
    if (ctx->block_index > 56) {
        while (ctx->block_index < 64)
            ctx->block[ctx->block_index++] = 0;
        sha256_transform(ctx);
        ctx->block_index = 0;
    }
    while (ctx->block_index < 56)
        ctx->block[ctx->block_index++] = 0;

    for (int i = 0; i < 8; i++) {
        ctx->block[ctx->block_index++] = (ctx->total_length >> (56 - i * 8)) & 0xFF;
    }
    sha256_transform(ctx);

    for (int i = 0; i < 8; i++) {
        hash[i * 4] = (ctx->h[i] >> 24) & 0xFF;
        hash[i * 4 + 1] = (ctx->h[i] >> 16) & 0xFF;
        hash[i * 4 + 2] = (ctx->h[i] >> 8) & 0xFF;
        hash[i * 4 + 3] = ctx->h[i] & 0xFF;
    }
}

void print_hash(const uint8_t hash[SHA256_BLOCK_SIZE]) {
    for (int i = 0; i < SHA256_BLOCK_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int main() {
    SHA256_CTX ctx;
    const char* input = "Hello, Cryptography in C! Let's hash it up!";
    size_t input_len = strlen(input);
    uint8_t hash[SHA256_BLOCK_SIZE];

    printf("Input: %s\n", input);
    sha256_init(&ctx);
    sha256_update(&ctx, (const uint8_t*)input, input_len);
    sha256_final(&ctx, hash);

    printf("SHA-256 Hash: ");
    print_hash(hash);

    return 0;
}