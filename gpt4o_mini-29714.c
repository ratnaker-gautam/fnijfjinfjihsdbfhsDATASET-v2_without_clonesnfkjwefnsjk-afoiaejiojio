//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SHA256_ROUNDS 64
#define SHA256_BLOCK_SIZE 64
#define SHA256_HASH_SIZE 32

typedef struct {
    uint32_t state[8];
    uint64_t bitlen;
    uint8_t data[SHA256_BLOCK_SIZE];
    size_t datalen;
} SHA256_CTX;

// SHA256 constants
static const uint32_t k[SHA256_ROUNDS] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
    0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
    0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
    0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7,
    0xc6ef3720, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
    0x650a7354, 0x766a0abb, 0x81c2c92e, 0x913f8c7c,
    0x9d9b1a0a, 0xc672b6fa, 0xca273ece, 0xd186b8c7,
    0xeada7dd6, 0xf57d4f7f, 0x06f067aa, 0x0a637dc5,
    0x113f9804, 0x1b710b35, 0x28db77f5, 0x32caab7b,
    0x3c9ebe0a, 0x431d67c4, 0x4cc5d4be, 0x597f299c,
    0x5fcb6fab, 0x6c44198c, 0x765a0d64, 0x81c2c92e,
    0x83867940, 0x90365196, 0x9eabf3aa, 0xb3c8a53c 
};

// Rotate right
#define ROTR(x, n) ((x >> n) | (x << (32 - n)))
// Choose function
#define CH(x, y, z) ((x & y) ^ (~x & z))
// Majority function
#define MAJ(x, y, z) ((x & y) ^ (x & z) ^ (y & z))
// Sigma functions
#define SIGMA0(x) (ROTR(x, 7) ^ ROTR(x, 18) ^ (x >> 3))
#define SIGMA1(x) (ROTR(x, 17) ^ ROTR(x, 19) ^ (x >> 10))
#define sigma0(x) (ROTR(x, 6) ^ ROTR(x, 11) ^ ROTR(x, 25))
#define sigma1(x) (ROTR(x, 17) ^ ROTR(x, 19) ^ (x >> 10))

// Initialize the SHA256 context
void sha256_init(SHA256_CTX *ctx) {
    ctx->datalen = 0;
    ctx->bitlen = 0;
    ctx->state[0] = 0x6a09e667;
    ctx->state[1] = 0xbb67ae85;
    ctx->state[2] = 0x3c6ef372;
    ctx->state[3] = 0xa54ff53a;
    ctx->state[4] = 0x510e527f;
    ctx->state[5] = 0x9b05688c;
    ctx->state[6] = 0x1f83d9ab;
    ctx->state[7] = 0x5be0cd19;
}

// Process a single block of data
void sha256_transform(SHA256_CTX *ctx, const uint8_t data[]) {
    uint32_t m[64];
    for (int i = 0; i < 16; ++i) {
        m[i] = (data[i * 4] << 24) | (data[i * 4 + 1] << 16) |
               (data[i * 4 + 2] << 8) | (data[i * 4 + 3]);
    }
    for (int i = 16; i < 64; ++i) {
        m[i] = sigma1(m[i - 2]) + m[i - 7] + sigma0(m[i - 15]) + m[i - 16];
    }

    uint32_t a = ctx->state[0];
    uint32_t b = ctx->state[1];
    uint32_t c = ctx->state[2];
    uint32_t d = ctx->state[3];
    uint32_t e = ctx->state[4];
    uint32_t f = ctx->state[5];
    uint32_t g = ctx->state[6];
    uint32_t h = ctx->state[7];

    for (int i = 0; i < SHA256_ROUNDS; ++i) {
        uint32_t t1 = h + SIGMA1(e) + CH(e, f, g) + k[i] + m[i];
        uint32_t t2 = SIGMA0(a) + MAJ(a, b, c);
        h = g;
        g = f;
        f = e;
        e = d + t1;
        d = c;
        c = b;
        b = a;
        a = t1 + t2;

        // Print internal state for introspection
        printf("t1: %08x, t2: %08x, a: %08x, b: %08x, c: %08x, d: %08x, e: %08x, f: %08x, g: %08x, h: %08x\n", t1, t2, a, b, c, d, e, f, g, h);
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

// Update the SHA256 context with new data
void sha256_update(SHA256_CTX *ctx, const uint8_t data[], size_t len) {
    for (size_t i = 0; i < len; ++i) {
        ctx->data[ctx->datalen++] = data[i];
        if (ctx->datalen == SHA256_BLOCK_SIZE) {
            sha256_transform(ctx, ctx->data);
            ctx->bitlen += 8 * SHA256_BLOCK_SIZE;
            ctx->datalen = 0;
        }
    }
}

// Finalize the SHA256 computation
void sha256_final(SHA256_CTX *ctx, uint8_t hash[]) {
    ctx->bitlen += ctx->datalen * 8;
    ctx->data[ctx->datalen++] = 0x80;

    if (ctx->datalen < 56) {
        memset(ctx->data + ctx->datalen, 0, 56 - ctx->datalen);
    } else {
        if (ctx->datalen < SHA256_BLOCK_SIZE) {
            memset(ctx->data + ctx->datalen, 0, SHA256_BLOCK_SIZE - ctx->datalen);
        }
        sha256_transform(ctx, ctx->data);
        memset(ctx->data, 0, 56);
    }

    for (int i = 0; i < 8; ++i) {
        ctx->data[56 + i * 4] = (ctx->bitlen >> (24 - i * 8)) & 0xff;
        ctx->data[57 + i * 4] = (ctx->bitlen >> (16 - i * 8)) & 0xff;
        ctx->data[58 + i * 4] = (ctx->bitlen >> (8 - i * 8)) & 0xff;
        ctx->data[59 + i * 4] = (ctx->bitlen >> (0 - i * 8)) & 0xff;
    }

    sha256_transform(ctx, ctx->data);
    for (int i = 0; i < 8; ++i) {
        hash[i * 4] = (ctx->state[i] >> 24) & 0xff;
        hash[i * 4 + 1] = (ctx->state[i] >> 16) & 0xff;
        hash[i * 4 + 2] = (ctx->state[i] >> 8) & 0xff;
        hash[i * 4 + 3] = (ctx->state[i] >> 0) & 0xff;
    }
}

void print_hash(uint8_t hash[]) {
    for (int i = 0; i < SHA256_HASH_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int main() {
    SHA256_CTX ctx;
    uint8_t hash[SHA256_HASH_SIZE];
    char input[256];

    printf("Welcome to the SHA-256 Hash Generator!\n");
    printf("Type a message to hash (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break;
        }

        sha256_init(&ctx);
        sha256_update(&ctx, (uint8_t *)input, strlen(input));
        sha256_final(&ctx, hash);

        printf("Hash: ");
        print_hash(hash);
    }

    printf("Goodbye!\n");
    return 0;
}