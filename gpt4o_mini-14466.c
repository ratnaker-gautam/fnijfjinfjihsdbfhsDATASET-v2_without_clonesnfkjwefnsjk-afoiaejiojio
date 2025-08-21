//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// SHA-256 related constants
#define BLOCK_SIZE 64
#define HASH_SIZE 32
#define ROTR(value, amount) ((value >> amount) | (value << (32 - amount)))
#define CH(x,y,z) ((x & y) ^ (~x & z))
#define MAJ(x,y,z) ((x & y) ^ (x & z) ^ (y & z))
#define SIGMA0(x) (ROTR(x, 7) ^ ROTR(x, 18) ^ (x >> 3))
#define SIGMA1(x) (ROTR(x, 17) ^ ROTR(x, 19) ^ (x >> 10))
#define sigma0(x) (ROTR(x, 2) ^ ROTR(x, 13) ^ ROTR(x, 22))
#define sigma1(x) (ROTR(x, 6) ^ ROTR(x, 11) ^ ROTR(x, 25))

// SHA-256 constants
static const uint32_t k[] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
    0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
    0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc67178f2
};

// SHA-256 context
typedef struct {
    uint32_t state[8];
    uint64_t bit_count;
    uint8_t buffer[BLOCK_SIZE];
    size_t buffer_size;
} SHA256_CTX;

// Function declarations
void sha256_init(SHA256_CTX *ctx);
void sha256_update(SHA256_CTX *ctx, const uint8_t *data, size_t len);
void sha256_final(SHA256_CTX *ctx, uint8_t digest[HASH_SIZE]);
void sha256_transform(SHA256_CTX *ctx, const uint8_t data[BLOCK_SIZE]);
void print_hash(const uint8_t digest[HASH_SIZE]);

// Initialize SHA-256 context
void sha256_init(SHA256_CTX *ctx) {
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

// Update SHA-256 context with new data
void sha256_update(SHA256_CTX *ctx, const uint8_t *data, size_t len) {
    ctx->bit_count += len * 8;
    size_t free_space = BLOCK_SIZE - ctx->buffer_size;

    if (len >= free_space) {
        memcpy(ctx->buffer + ctx->buffer_size, data, free_space);
        sha256_transform(ctx, ctx->buffer);
        for (size_t i = free_space; i + BLOCK_SIZE <= len; i += BLOCK_SIZE) {
            sha256_transform(ctx, data + i);
        }
        ctx->buffer_size = 0;
    } else {
        memcpy(ctx->buffer + ctx->buffer_size, data, len);
        ctx->buffer_size += len;
    }
}

// Finalize SHA-256 hash calculation
void sha256_final(SHA256_CTX *ctx, uint8_t digest[HASH_SIZE]) {
    ctx->buffer[ctx->buffer_size++] = 0x80;

    if (ctx->buffer_size > BLOCK_SIZE - 8) {
        memset(ctx->buffer + ctx->buffer_size, 0, BLOCK_SIZE - ctx->buffer_size);
        sha256_transform(ctx, ctx->buffer);
        ctx->buffer_size = 0;
    }
    
    memset(ctx->buffer + ctx->buffer_size, 0, BLOCK_SIZE - ctx->buffer_size);
    uint64_t bit_count_be = __builtin_bswap64(ctx->bit_count);
    memcpy(ctx->buffer + BLOCK_SIZE - 8, &bit_count_be, 8);
    sha256_transform(ctx, ctx->buffer);
    
    for (int i = 0; i < 8; i++) {
        digest[i * 4] = (ctx->state[i] >> 24) & 0xff;
        digest[i * 4 + 1] = (ctx->state[i] >> 16) & 0xff;
        digest[i * 4 + 2] = (ctx->state[i] >> 8) & 0xff;
        digest[i * 4 + 3] = ctx->state[i] & 0xff;
    }
}

// Perform transformation on the SHA-256 context
void sha256_transform(SHA256_CTX *ctx, const uint8_t data[BLOCK_SIZE]) {
    uint32_t w[64];
    for (int i = 0; i < 16; i++) {
        w[i] = (data[i * 4] << 24) | (data[i * 4 + 1] << 16) |
               (data[i * 4 + 2] << 8) | (data[i * 4 + 3]);
    }

    for (int i = 16; i < 64; i++) {
        w[i] = SIGMA1(w[i - 2]) + w[i - 7] + SIGMA0(w[i - 15]) + w[i - 16];
    }

    uint32_t a = ctx->state[0];
    uint32_t b = ctx->state[1];
    uint32_t c = ctx->state[2];
    uint32_t d = ctx->state[3];
    uint32_t e = ctx->state[4];
    uint32_t f = ctx->state[5];
    uint32_t g = ctx->state[6];
    uint32_t h = ctx->state[7];

    for (int i = 0; i < 64; i++) {
        uint32_t temp1 = h + sigma1(e) + CH(e, f, g) + k[i] + w[i];
        uint32_t temp2 = sigma0(a) + MAJ(a, b, c);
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

// Print SHA-256 hash
void print_hash(const uint8_t digest[HASH_SIZE]) {
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", digest[i]);
    }
    printf("\n");
}

// Main function for testing
int main() {
    SHA256_CTX ctx;
    uint8_t digest[HASH_SIZE];

    sha256_init(&ctx);
    const char *message = "Hello, secure world!";
    sha256_update(&ctx, (const uint8_t *)message, strlen(message));
    sha256_final(&ctx, digest);

    printf("SHA-256 hash of \"%s\": ", message);
    print_hash(digest);

    return 0;
}