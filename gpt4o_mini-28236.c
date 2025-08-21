//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SHA256_BLOCK_SIZE 32
#define SHA256_DIGEST_SIZE (SHA256_BLOCK_SIZE * 2 + 1)

typedef struct {
    uint32_t state[8];
    uint64_t bitlen;
    uint8_t data[64];
    size_t datalen;
} SHA256_CTX;

void sha256_transform(SHA256_CTX *ctx, const uint8_t data[]);
void sha256_init(SHA256_CTX *ctx);
void sha256_update(SHA256_CTX *ctx, const uint8_t data[], size_t len);
void sha256_final(SHA256_CTX *ctx, uint8_t hash[]);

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
    0x19a4c116, 0x1e376c48, 0x2748774c, 0x34b0bcb5,
    0x391c0cb3, 0x4ed8aa11, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
    0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

static const uint32_t initial_hash_values[8] = {
    0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
    0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19
};

void sha256_init(SHA256_CTX *ctx) {
    ctx->datalen = 0;
    ctx->bitlen = 0;
    memcpy(ctx->state, initial_hash_values, sizeof(initial_hash_values));
}

void sha256_update(SHA256_CTX *ctx, const uint8_t data[], size_t len) {
    for (size_t i = 0; i < len; i++) {
        ctx->data[ctx->datalen] = data[i];
        ctx->datalen++;
        if (ctx->datalen == 64) {
            sha256_transform(ctx, ctx->data);
            ctx->bitlen += 512;
            ctx->datalen = 0;
        }
    }
}

void sha256_final(SHA256_CTX *ctx, uint8_t hash[]) {
    ctx->bitlen += ctx->datalen * 8;
    ctx->data[ctx->datalen] = 0x80;

    if (ctx->datalen < 56) {
        memset(ctx->data + ctx->datalen + 1, 0, 55 - ctx->datalen);
    } else {
        memset(ctx->data + ctx->datalen + 1, 0, 63 - ctx->datalen);
        sha256_transform(ctx, ctx->data);
        memset(ctx->data, 0, 56);
    }
    
    for (int i = 0; i < 8; i++) {
        ctx->data[56 + i] = (ctx->bitlen >> (56 - i * 8)) & 0xFF;
    }
    
    sha256_transform(ctx, ctx->data);
    for (int i = 0; i < 8; i++) {
        hash[i * 4] = (ctx->state[i] >> 24) & 0xFF;
        hash[i * 4 + 1] = (ctx->state[i] >> 16) & 0xFF;
        hash[i * 4 + 2] = (ctx->state[i] >> 8) & 0xFF;
        hash[i * 4 + 3] = ctx->state[i] & 0xFF;
    }
}

void sha256_transform(SHA256_CTX *ctx, const uint8_t data[]) {
    uint32_t a, b, c, d, e, f, g, h, i, j;
    uint32_t m[64];
    for (i = 0; i < 16; i++) {
        m[i] = (data[i * 4] << 24) | (data[i * 4 + 1] << 16) |
               (data[i * 4 + 2] << 8) | (data[i * 4 + 3]);
    }
    for (i = 16; i < 64; i++) {
        m[i] = (m[i - 16] + (m[i - 7]) + 
                 (m[i - 15] >> 7 | m[i - 15] << 25) + 
                 (m[i - 15] >> 18 | m[i - 15] << 14) + 
                 (m[i - 7] >> 3 | m[i - 7] << 29)) & 0xFFFFFFFF;
    }

    a = ctx->state[0];
    b = ctx->state[1];
    c = ctx->state[2];
    d = ctx->state[3];
    e = ctx->state[4];
    f = ctx->state[5];
    g = ctx->state[6];
    h = ctx->state[7];

    for (i = 0; i < 64; i++) {
        uint32_t t1 = h + ((e >> 6 | e << 26) 
             ^ (e >> 11 | e << 21) 
             ^ (e >> 25 | e << 7)) + (g ^ (e & (f ^ g))) + k[i] + m[i];
        uint32_t t2 = ((a >> 2 | a << 30) 
             ^ (a >> 13 | a << 19) 
             ^ (a >> 22 | a << 10)) + ((a & b) | (c & (a | b)));
        h = g; 
        g = f; 
        f = e; 
        e = (d + t1) & 0xFFFFFFFF;
        d = (c + t2) & 0xFFFFFFFF;
        c = b; 
        b = a; 
        a = (t1 + t2) & 0xFFFFFFFF;
    }

    ctx->state[0] = (ctx->state[0] + a) & 0xFFFFFFFF;
    ctx->state[1] = (ctx->state[1] + b) & 0xFFFFFFFF;
    ctx->state[2] = (ctx->state[2] + c) & 0xFFFFFFFF;
    ctx->state[3] = (ctx->state[3] + d) & 0xFFFFFFFF;
    ctx->state[4] = (ctx->state[4] + e) & 0xFFFFFFFF;
    ctx->state[5] = (ctx->state[5] + f) & 0xFFFFFFFF;
    ctx->state[6] = (ctx->state[6] + g) & 0xFFFFFFFF;
    ctx->state[7] = (ctx->state[7] + h) & 0xFFFFFFFF;
}

void print_hash(uint8_t hash[]) {
    for (int i = 0; i < SHA256_BLOCK_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int main() {
    SHA256_CTX ctx;
    uint8_t hash[SHA256_BLOCK_SIZE];
    const char *input_string = "Hello, world! This is a cryptographic hash example.";
    
    sha256_init(&ctx);
    sha256_update(&ctx, (uint8_t *)input_string, strlen(input_string));
    sha256_final(&ctx, hash);

    printf("Input: %s\n", input_string);
    printf("SHA-256 Hash: ");
    print_hash(hash);

    return 0;
}