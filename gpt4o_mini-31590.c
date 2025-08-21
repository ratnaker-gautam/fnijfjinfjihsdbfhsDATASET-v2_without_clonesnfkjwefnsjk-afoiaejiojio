//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SHA256_BLOCK_SIZE 32  // SHA256 outputs a 32 byte digest

typedef struct {
    uint32_t state[8];
    uint64_t bit_count;
    uint8_t buffer[64];
    size_t buffer_size;
} SHA256_CTX;

static const uint32_t k[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0x390c6c79,
    0x4ed8aa4a, 0x5b929e5d, 0x1b83a1e5, 0x82bfee00,
    0x4c670a59, 0xa4506ceb, 0x0cb76a29, 0x98bca7cd,
    0x3d9e8d80, 0x1f83d9ab, 0x5be0cd19, 0x135f9e45,
    // additional constants for the SHA256 algorithm
    0x76c74866, 0xB475A3E4, 0xE36F9C17, 0xF8B63935,
    0x6A5A5A21, 0xFFFA9B94, 0xC67C66FD, 0x03D2DA7D,
    0x9C1E98EA, 0xE8830B94, 0xD6DBA0B2, 0xA5B0A4B4,
    0x2D67828A, 0xCB7511B9, 0x7FA3281A, 0x121B64DE,
    0xEF7A2008, 0x3D7B0B48, 0xB84F65CD, 0x6CA91EB4,
    0xF5C3D93F, 0x9F1FC992, 0x597E3D90, 0x72C34B2D,
    0x3DB49D61, 0xFA4418C7, 0x24B5A667, 0xB096F7B4,
    0xD2F5652A, 0xA3DCC1BB, 0x3E2D6D1C, 0xB9D2B020
};

void initialize_sha256(SHA256_CTX *ctx) {
    ctx->state[0] = 0x6a09e667;
    ctx->state[1] = 0xbb67ae85;
    ctx->state[2] = 0x3c6ef372;
    ctx->state[3] = 0xa54ff53a;
    ctx->state[4] = 0x510e527f;
    ctx->state[5] = 0x9b05688c;
    ctx->state[6] = 0x1f83d9ab;
    ctx->state[7] = 0x5be0cd19;
    ctx->bit_count = 0;
    ctx->buffer_size = 0;
}

void process_block(SHA256_CTX *ctx) {
    uint32_t w[64];
    for (int i = 0; i < 16; i++) {
        w[i] = (ctx->buffer[i * 4] << 24) |
               (ctx->buffer[i * 4 + 1] << 16) |
               (ctx->buffer[i * 4 + 2] << 8) |
               (ctx->buffer[i * 4 + 3]);
    }
    for (int i = 16; i < 64; i++) {
        w[i] = w[i - 16] + (w[i - 15] >> 3) + (w[i - 7]) + (w[i - 2] << 11);
    }
    uint32_t a = ctx->state[0], b = ctx->state[1], c = ctx->state[2], d = ctx->state[3];
    uint32_t e = ctx->state[4], f = ctx->state[5], g = ctx->state[6], h = ctx->state[7];

    for (int i = 0; i < 64; i++) {
        uint32_t temp1 = h + (e << 9) + ((f ^ g) & (h ^ e)) + k[i] + w[i];
        uint32_t temp2 = (a << 7) + (b & (a | d));
        h = g; g = f; f = e; e = d + temp1;
        d = c; c = b; b = a; a = temp1 + temp2;
    }
    ctx->state[0] += a; ctx->state[1] += b; ctx->state[2] += c; ctx->state[3] += d;
    ctx->state[4] += e; ctx->state[5] += f; ctx->state[6] += g; ctx->state[7] += h;
}

void sha256_update(SHA256_CTX *ctx, const uint8_t *data, size_t len) {
    ctx->bit_count += len * 8;
    size_t i = 0;

    while (len > 0) {
        size_t space_left = 64 - ctx->buffer_size;
        size_t to_copy = len < space_left ? len : space_left;
        memcpy(ctx->buffer + ctx->buffer_size, data + i, to_copy);
        ctx->buffer_size += to_copy;
        len -= to_copy;
        i += to_copy;

        if (ctx->buffer_size == 64) {
            process_block(ctx);
            ctx->buffer_size = 0;
        }
    }
}

void sha256_final(SHA256_CTX *ctx, uint8_t hash[SHA256_BLOCK_SIZE]) {
    ctx->buffer[ctx->buffer_size++] = 0x80;
    if (ctx->buffer_size > 56) {
        memset(ctx->buffer + ctx->buffer_size, 0, 64 - ctx->buffer_size);
        process_block(ctx);
        ctx->buffer_size = 0;
    }
    memset(ctx->buffer + ctx->buffer_size, 0, 56 - ctx->buffer_size);
    for (int i = 0; i < 8; i++) {
        ctx->buffer[56 + i] = (ctx->bit_count >> (56 - i * 8)) & 0xff;
    }
    process_block(ctx);
    for (int i = 0; i < 8; i++) {
        hash[i * 4] = (ctx->state[i] >> 24) & 0xff;
        hash[i * 4 + 1] = (ctx->state[i] >> 16) & 0xff;
        hash[i * 4 + 2] = (ctx->state[i] >> 8) & 0xff;
        hash[i * 4 + 3] = (ctx->state[i]) & 0xff;
    }
}

void sha256(const uint8_t *data, size_t len, uint8_t hash[SHA256_BLOCK_SIZE]) {
    SHA256_CTX ctx;
    initialize_sha256(&ctx);
    sha256_update(&ctx, data, len);
    sha256_final(&ctx, hash);
}

int main() {
    const char *input = "Hello, world!";
    uint8_t hash[SHA256_BLOCK_SIZE];
    
    sha256((const uint8_t *)input, strlen(input), hash);

    printf("SHA-256 hash of \"%s\": ", input);
    for (int i = 0; i < SHA256_BLOCK_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");

    return 0;
}