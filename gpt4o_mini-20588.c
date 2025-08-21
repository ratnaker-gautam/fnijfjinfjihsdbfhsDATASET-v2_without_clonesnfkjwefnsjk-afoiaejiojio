//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// SHA-256 constants as defined in the standard
static const uint32_t k[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
    0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
    0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
    0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76c52b37,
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

// SHA-256 context structure
typedef struct {
    uint32_t h[8];
    uint32_t data[64];
    uint32_t datalen;
    uint64_t bitlen;
} SHA256_CTX;

// Function prototypes
void SHA256_init(SHA256_CTX *ctx);
void SHA256_update(SHA256_CTX *ctx, const uint8_t *data, size_t len);
void SHA256_final(SHA256_CTX *ctx, uint8_t *hash);
void SHA256_transform(SHA256_CTX *ctx, const uint8_t *data);
void to_hex_string(const uint8_t *hash, char *output);

// Initialization of the SHA-256 context
void SHA256_init(SHA256_CTX *ctx) {
    ctx->h[0] = 0x6a09e667;
    ctx->h[1] = 0xbb67ae85;
    ctx->h[2] = 0x3c6ef372;
    ctx->h[3] = 0xa54ff53a;
    ctx->h[4] = 0x510e527f;
    ctx->h[5] = 0x9b05688c;
    ctx->h[6] = 0x1f83d9ab;
    ctx->h[7] = 0x5be0cd19;
    ctx->datalen = 0;
    ctx->bitlen = 0;
}

// A helper function to perform the hashing operations
void SHA256_update(SHA256_CTX *ctx, const uint8_t *data, size_t len) {
    for (size_t i = 0; i < len; i++) {
        ctx->data[ctx->datalen++] = data[i];
        if (ctx->datalen == 64) {
            SHA256_transform(ctx, ctx->data);
            ctx->bitlen += 512;
            ctx->datalen = 0;
        }
    }
}

// SHA-256 transformation function
void SHA256_transform(SHA256_CTX *ctx, const uint8_t *data) {
    uint32_t m[64], i, j;
    for (i = 0, j = 0; i < 16; i++, j += 4) {
        m[i] = (data[j] << 24) | (data[j + 1] << 16) | (data[j + 2] << 8) | (data[j + 3]);
    }
    for (; i < 64; i++) {
        m[i] = 0;
    }

    uint32_t a = ctx->h[0];
    uint32_t b = ctx->h[1];
    uint32_t c = ctx->h[2];
    uint32_t d = ctx->h[3];
    uint32_t e = ctx->h[4];
    uint32_t f = ctx->h[5];
    uint32_t g = ctx->h[6];
    uint32_t h = ctx->h[7];

    for (i = 0; i < 64; i++) {
        uint32_t temp1 = h + ((e & f) ^ (~e & g)) + k[i] + m[i];
        uint32_t temp2 = ((a & b) ^ (a & c) ^ (b & c));
        h = g;
        g = f;
        f = e;
        e = d + temp1;
        d = c;
        c = b;
        b = a;
        a = temp1 + temp2;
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

// Finalize the hash and produce the output
void SHA256_final(SHA256_CTX *ctx, uint8_t *hash) {
    uint32_t i = ctx->datalen;

    if (ctx->datalen < 56) {
        ctx->data[i++] = 0x80;
        while (i < 56) {
            ctx->data[i++] = 0x00;
        }
    } else {
        ctx->data[i++] = 0x80;
        while (i < 64) {
            ctx->data[i++] = 0x00;
        }
        SHA256_transform(ctx, ctx->data);
        memset(ctx->data, 0, 56);
    }

    ctx->bitlen += ctx->datalen * 8;
    ctx->data[63] = ctx->bitlen;
    ctx->data[62] = ctx->bitlen >> 8;
    ctx->data[61] = ctx->bitlen >> 16;
    ctx->data[60] = ctx->bitlen >> 24;
    ctx->data[59] = ctx->bitlen >> 32;
    ctx->data[58] = ctx->bitlen >> 40;
    ctx->data[57] = ctx->bitlen >> 48;
    ctx->data[56] = ctx->bitlen >> 56;
    SHA256_transform(ctx, ctx->data);

    for (i = 0; i < 8; i++) {
        hash[i * 4] = (ctx->h[i] >> 24) & 0xFF;
        hash[i * 4 + 1] = (ctx->h[i] >> 16) & 0xFF;
        hash[i * 4 + 2] = (ctx->h[i] >> 8) & 0xFF;
        hash[i * 4 + 3] = (ctx->h[i]) & 0xFF;
    }
}

// Convert the hash to a hex string representation
void to_hex_string(const uint8_t *hash, char *output) {
    for (int i = 0; i < 32; i++) {
        sprintf(output + (i * 2), "%02x", hash[i]);
    }
    output[64] = '\0';
}

// Driver program to test the SHA-256 implementation
int main() {
    SHA256_CTX ctx;
    uint8_t hash[32];
    char output[65];

    // Let's hash some strings
    const char *input = "The quick brown fox jumps over the lazy dog";
    SHA256_init(&ctx);
    SHA256_update(&ctx, (const uint8_t *)input, strlen(input));
    SHA256_final(&ctx, hash);
    to_hex_string(hash, output);

    printf("Input: \"%s\"\n", input);
    printf("SHA-256 Hash: %s\n", output);

    // Let's hash another input
    input = "Another curious string to hash!";
    SHA256_init(&ctx);
    SHA256_update(&ctx, (const uint8_t *)input, strlen(input));
    SHA256_final(&ctx, hash);
    to_hex_string(hash, output);

    printf("Input: \"%s\"\n", input);
    printf("SHA-256 Hash: %s\n", output);

    return 0;
}