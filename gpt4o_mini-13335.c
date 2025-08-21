//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

// SHA-256 Hash Function Implementation
#define SHA256_BLOCK_SIZE 32 // SHA256 outputs a 256 bit hash (32 bytes)

typedef struct {
    uint32_t state[8]; // State (A, B, C, D, E, F, G, H)
    uint64_t count;    // Number of bits processed
    unsigned char buffer[64]; // Input buffer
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
    0x19a4c116, 0x1e376c48, 0x2748774c, 0x34b0bcb5,
    0x391c0cb3, 0x4ed8aa11, 0x5b9cca4f, 0x682e6ff3,
    0x748f8218, 0x78a5636f, 0x84c87814, 0x8cc70208,
    0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

// Right Rotate
#define ROTR(x,n) (((x) >> (n)) | ((x) << (32-(n))))

// SHA256 Initialization
void sha256_init(SHA256_CTX *ctx) {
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

// Process a single block of data
void sha256_transform(SHA256_CTX *ctx, const unsigned char data[]) {
    uint32_t a, b, c, d, e, f, g, h, i, j, t1, t2;
    uint32_t m[64];

    for (i = 0; i < 16; ++i) {
        m[i] = (data[i * 4] << 24) | (data[i * 4 + 1] << 16) |
               (data[i * 4 + 2] << 8) | (data[i * 4 + 3]);
    }
    for (i = 16; i < 64; ++i) {
        m[i] = m[i - 16] + (ROTR(m[i - 15], 7) ^ ROTR(m[i - 15], 18) ^ (m[i - 15] >> 3)) +
                           m[i - 7] + (ROTR(m[i - 2], 17) ^ ROTR(m[i - 2], 19) ^ (m[i - 2] >> 10));
    }

    a = ctx->state[0];
    b = ctx->state[1];
    c = ctx->state[2];
    d = ctx->state[3];
    e = ctx->state[4];
    f = ctx->state[5];
    g = ctx->state[6];
    h = ctx->state[7];

    for (i = 0; i < 64; ++i) {
        t1 = h + (ROTR(e, 6) ^ ROTR(e, 11) ^ ROTR(e, 25)) + 
             ((e & f) ^ (~e & g)) + k[i] + m[i];
        t2 = (ROTR(a, 2) ^ ROTR(a, 13) ^ ROTR(a, 22)) + 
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

    ctx->state[0] += a;
    ctx->state[1] += b;
    ctx->state[2] += c;
    ctx->state[3] += d;
    ctx->state[4] += e;
    ctx->state[5] += f;
    ctx->state[6] += g;
    ctx->state[7] += h;
}

// Finalize the hash computation
void sha256_final(SHA256_CTX *ctx, unsigned char hash[]) {
    uint32_t i;

    // Pad the buffer with a 1 bit, followed by 0 bits
    ctx->buffer[ctx->count++ % 64] = 0x80;
    if (ctx->count % 64 > 56) {
        while (ctx->count % 64 != 0) {
            ctx->buffer[ctx->count++ % 64] = 0x00;
        }
        sha256_transform(ctx, ctx->buffer);
    }

    // Pad with zeros until the last 8 bytes
    while (ctx->count % 64 != 56) {
        ctx->buffer[ctx->count++ % 64] = 0x00;
    }

    // Append the total number of bits processed
    for (i = 0; i < 8; ++i) {
        ctx->buffer[ctx->count++ % 64] = (ctx->count * 8 >> (56 - i * 8)) & 0xFF;
    }

    sha256_transform(ctx, ctx->buffer);

    for (i = 0; i < 8; ++i) {
        hash[i * 4] = (ctx->state[i] >> 24) & 0xFF;
        hash[i * 4 + 1] = (ctx->state[i] >> 16) & 0xFF;
        hash[i * 4 + 2] = (ctx->state[i] >> 8) & 0xFF;
        hash[i * 4 + 3] = ctx->state[i] & 0xFF;
    }
}

// Hashing function interface
void hash_string(const char *str, unsigned char hash[]) {
    SHA256_CTX ctx;
    sha256_init(&ctx);
    size_t length = strlen(str);
    for (size_t i = 0; i < length; ++i) {
        ctx.buffer[ctx.count++ % 64] = str[i];
        if (ctx.count % 64 == 0) {
            sha256_transform(&ctx, ctx.buffer);
        }
    }
    sha256_final(&ctx, hash);
}

// Print hash in hexadecimal format
void print_hash(unsigned char hash[]) {
    for (int i = 0; i < SHA256_BLOCK_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int main() {
    char input[256];
    unsigned char hash[SHA256_BLOCK_SIZE];

    printf("Welcome to the SHA-256 hash generator!\n");
    printf("Enter a string to hash: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline

    hash_string(input, hash);
    printf("The SHA-256 hash of \"%s\" is:\n", input);
    print_hash(hash);

    return 0;
}