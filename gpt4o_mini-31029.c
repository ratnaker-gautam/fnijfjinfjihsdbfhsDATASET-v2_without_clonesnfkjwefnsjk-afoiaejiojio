//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SHA256_BLOCK_SIZE 32 
#define SHA256_ROUNDS 64
#define SHA256_WORDS 8

typedef struct {
    uint32_t state[SHA256_WORDS];
    uint32_t count[2];
    unsigned char buffer[64];
} SHA256_CTX;

// Function prototypes
void SHA256_Init(SHA256_CTX *ctx);
void SHA256_Update(SHA256_CTX *ctx, const unsigned char *data, size_t len);
void SHA256_Final(unsigned char *hash, SHA256_CTX *ctx);
static void SHA256_Transform(SHA256_CTX *ctx, const unsigned char *data);
static void SHA256_Pad(SHA256_CTX *ctx);
void SHA256(const unsigned char *data, size_t len, unsigned char *hash);

// Rotate right function
static inline uint32_t ROTR(uint32_t x, uint32_t n) {
    return (x >> n) | (x << (32 - n));
}

// SHA256 initialization
void SHA256_Init(SHA256_CTX *ctx) {
    ctx->count[0] = ctx->count[1] = 0;

    ctx->state[0] = 0x6a09e667;
    ctx->state[1] = 0xbb67ae85;
    ctx->state[2] = 0x3c6ef372;
    ctx->state[3] = 0xa54ff53a;
    ctx->state[4] = 0x510e527f;
    ctx->state[5] = 0x9b05688c;
    ctx->state[6] = 0x1f83d9ab;
    ctx->state[7] = 0x5be0cd19;
}

// SHA256 padding
static void SHA256_Pad(SHA256_CTX *ctx) {
    unsigned char padding[64] = {0x80};
    size_t pad_len;
    size_t new_len;

    pad_len = (ctx->count[0] + 8) % 64;
    new_len = (pad_len < 56) ? (56 - pad_len) : (120 - pad_len);

    SHA256_Update(ctx, padding, new_len);
    ctx->count[1] = (ctx->count[1] + 8 * ctx->count[0]) & 0xFFFFFFFF;
    ctx->buffer[56] = (ctx->count[1] >> 24) & 0xFF;
    ctx->buffer[57] = (ctx->count[1] >> 16) & 0xFF;
    ctx->buffer[58] = (ctx->count[1] >> 8) & 0xFF;
    ctx->buffer[59] = (ctx->count[1]) & 0xFF;
    ctx->buffer[60] = (ctx->count[0] >> 24) & 0xFF;
    ctx->buffer[61] = (ctx->count[0] >> 16) & 0xFF;
    ctx->buffer[62] = (ctx->count[0] >> 8) & 0xFF;
    ctx->buffer[63] = (ctx->count[0]) & 0xFF;

    SHA256_Transform(ctx, ctx->buffer);
}

// Process a block of data
static void SHA256_Transform(SHA256_CTX *ctx, const unsigned char *data) {
    uint32_t a, b, c, d, e, f, g, h, temp1, temp2;
    uint32_t m[SHA256_ROUNDS];
    int t;

    for (t = 0; t < 16; ++t) {
        m[t] = (data[t * 4] << 24) | (data[t * 4 + 1] << 16) |
               (data[t * 4 + 2] << 8) | (data[t * 4 + 3]);
    }
    
    for (t = 16; t < SHA256_ROUNDS; ++t) {
        m[t] = ROTR(m[t - 2], 17) ^ ROTR(m[t - 2], 19) ^ (m[t - 2] >> 10);
        m[t] += m[t - 7] + ROTR(m[t - 15], 7) ^ ROTR(m[t - 15], 18) ^ (m[t - 15] >> 3);
        m[t] += m[t - 16];
    }

    a = ctx->state[0];
    b = ctx->state[1];
    c = ctx->state[2];
    d = ctx->state[3];
    e = ctx->state[4];
    f = ctx->state[5];
    g = ctx->state[6];
    h = ctx->state[7];

    for (t = 0; t < SHA256_ROUNDS; ++t) {
        temp1 = h + (ROTR(e, 6) ^ ROTR(e, 11) ^ ROTR(e, 25)) +
                ((e & f) ^ (~e & g)) + 0x428a2f98 + m[t];
        temp2 = (ROTR(a, 2) ^ ROTR(a, 13) ^ ROTR(a, 22)) +
                ((a & b) ^ (a & c) ^ (b & c));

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

// Update the context with new data
void SHA256_Update(SHA256_CTX *ctx, const unsigned char *data, size_t len) {
    size_t buffer_space = 64 - (ctx->count[0] % 64);
    ctx->count[0] += len;

    if (len >= buffer_space) {
        memcpy(ctx->buffer + (64 - buffer_space), data, buffer_space);
        SHA256_Transform(ctx, ctx->buffer);
        data += buffer_space;
        len -= buffer_space;

        while (len >= 64) {
            SHA256_Transform(ctx, data);
            data += 64;
            len -= 64;
        }
    }

    memcpy(ctx->buffer + (ctx->count[0] % 64), data, len);
}

// Finalize and produce the hash
void SHA256_Final(unsigned char *hash, SHA256_CTX *ctx) {
    SHA256_Pad(ctx);
    for (int i = 0; i < SHA256_WORDS; i++) {
        hash[i * 4] = (ctx->state[i] >> 24) & 0xFF;
        hash[i * 4 + 1] = (ctx->state[i] >> 16) & 0xFF;
        hash[i * 4 + 2] = (ctx->state[i] >> 8) & 0xFF;
        hash[i * 4 + 3] = (ctx->state[i]) & 0xFF;
    }
}

// Simple interface to compute the SHA256 hash of a given input
void SHA256(const unsigned char *data, size_t len, unsigned char *hash) {
    SHA256_CTX ctx;
    SHA256_Init(&ctx);
    SHA256_Update(&ctx, data, len);
    SHA256_Final(hash, &ctx);
}

int main() {
    char input[256];
    unsigned char hash[SHA256_BLOCK_SIZE];

    printf("Enter a string to hash: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    SHA256((unsigned char *)input, strlen(input), hash);

    printf("SHA-256 Hash: ");
    for (int i = 0; i < SHA256_BLOCK_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
    return 0;
}