//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Constants for SHA-256
#define SHA256_BLOCK_SIZE 32 // SHA256 outputs a 32 byte digest

typedef struct {
    uint8_t data[64];
    uint32_t datalen;
    uint64_t bitlen;
    uint32_t state[8];
} SHA256_CTX;

// SHA256 functions and constants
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
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5,
    0x391c0cb3, 0x4ed8aa80, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
    0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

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

void sha256_update(SHA256_CTX *ctx, const uint8_t *data, size_t len) {
    for (size_t i = 0; i < len; i++) {
        ctx->data[ctx->datalen] = data[i];
        ctx->datalen++;
        if (ctx->datalen == 64) {
            uint32_t m[64] = {0};
            for (int j = 0; j < 16; j++) {
                m[j] = ((uint32_t) ctx->data[j * 4] << 24) |
                        ((uint32_t) ctx->data[j * 4 + 1] << 16) |
                        ((uint32_t) ctx->data[j * 4 + 2] << 8) |
                        ((uint32_t) ctx->data[j * 4 + 3]);
            }
            
            // Remaining data processing...
            for (int j = 16; j < 64; j++) {
                uint32_t s0 = (m[j - 15] >> 7) ^ (m[j - 15] >> 18) ^ (m[j - 15] >> 3);
                uint32_t s1 = (m[j - 2] >> 17) ^ (m[j - 2] >> 19) ^ (m[j - 2] >> 10);
                m[j] = m[j - 16] + s0 + m[j - 7] + s1;
            }
            
            // Initialize working variables
            uint32_t a = ctx->state[0];
            uint32_t b = ctx->state[1];
            uint32_t c = ctx->state[2];
            uint32_t d = ctx->state[3];
            uint32_t e = ctx->state[4];
            uint32_t f = ctx->state[5];
            uint32_t g = ctx->state[6];
            uint32_t h = ctx->state[7];
            
            // Compression function main loop
            for (int j = 0; j < 64; j++) {
                uint32_t temp1 = h + ((e >> 6) ^ (e >> 11) ^ (e >> 25)) + ((e & f) ^ (~e & g)) + k[j] + m[j];
                uint32_t temp2 = ((a >> 2) ^ (a >> 13) ^ (a >> 22)) + ((a & b) ^ (a & c) ^ (b & c));
                
                h = g;
                g = f;
                f = e;
                e = d + temp1;
                d = c;
                c = b;
                b = a;
                a = temp1 + temp2;
            }
            
            // Add the compressed chunk to the current hash value
            ctx->state[0] += a;
            ctx->state[1] += b;
            ctx->state[2] += c;
            ctx->state[3] += d;
            ctx->state[4] += e;
            ctx->state[5] += f;
            ctx->state[6] += g;
            ctx->state[7] += h;

            ctx->datalen = 0;
        }
    }
}

void sha256_final(SHA256_CTX *ctx, uint8_t *hash) {
    uint32_t i = ctx->datalen;

    // Pad whatever data is left in the buffer
    if (i < 56) {
        ctx->data[i++] = 0x80;
        while (i < 56) ctx->data[i++] = 0x00;
    } else {
        ctx->data[i++] = 0x80;
        while (i < 64) ctx->data[i++] = 0x00;
        sha256_update(ctx, ctx->data, 64);
        memset(ctx->data, 0, 56);
    }

    // Append to the padding the total message length in bits
    ctx->bitlen += ctx->datalen * 8;
    ctx->data[56] = (ctx->bitlen >> 56) & 0xff;
    ctx->data[57] = (ctx->bitlen >> 48) & 0xff;
    ctx->data[58] = (ctx->bitlen >> 40) & 0xff;
    ctx->data[59] = (ctx->bitlen >> 32) & 0xff;
    ctx->data[60] = (ctx->bitlen >> 24) & 0xff;
    ctx->data[61] = (ctx->bitlen >> 16) & 0xff;
    ctx->data[62] = (ctx->bitlen >> 8) & 0xff;
    ctx->data[63] = (ctx->bitlen) & 0xff;
    sha256_update(ctx, ctx->data, 64);

    // Produce the final hash value (big-endian)
    for (i = 0; i < 4; i++) {
        hash[i] = (ctx->state[0] >> (24 - i * 8)) & 0xff;
        hash[i + 4] = (ctx->state[1] >> (24 - i * 8)) & 0xff;
        hash[i + 8] = (ctx->state[2] >> (24 - i * 8)) & 0xff;
        hash[i + 12] = (ctx->state[3] >> (24 - i * 8)) & 0xff;
        hash[i + 16] = (ctx->state[4] >> (24 - i * 8)) & 0xff;
        hash[i + 20] = (ctx->state[5] >> (24 - i * 8)) & 0xff;
        hash[i + 24] = (ctx->state[6] >> (24 - i * 8)) & 0xff;
        hash[i + 28] = (ctx->state[7] >> (24 - i * 8)) & 0xff;
    }
}

void print_hash(uint8_t *hash) {
    for (int i = 0; i < SHA256_BLOCK_SIZE; i++)
        printf("%02x", hash[i]);
    printf("\n");
}

int main() {
    SHA256_CTX ctx;
    uint8_t hash[SHA256_BLOCK_SIZE];
    const char *text = "Hello, world!";

    sha256_init(&ctx);
    sha256_update(&ctx, (uint8_t *)text, strlen(text));
    sha256_final(&ctx, hash);

    printf("SHA-256(\"%s\") = ", text);
    print_hash(hash);

    return 0;
}