//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define HASH_SIZE 32
#define BLOCK_SIZE 64

typedef struct {
    uint8_t data[BLOCK_SIZE]; // 64 bytes block
    size_t datalen;           // Current length of data
    uint64_t bitlen;         // Total length of input data in bits
    uint32_t state[8];       // 8 state variables
} SHA256_CTX;

// Rotate right
static inline uint32_t ROTR(uint32_t x, uint32_t n) {
    return (x >> n) | (x << (32 - n));
}

// Choice function
static inline uint32_t CH(uint32_t x, uint32_t y, uint32_t z) {
    return (x & y) ^ (~x & z);
}

// Majority function
static inline uint32_t MAJ(uint32_t x, uint32_t y, uint32_t z) {
    return (x & y) ^ (x & z) ^ (y & z);
}

// Sigma functions
static inline uint32_t SIGMA0(uint32_t x) {
    return ROTR(x, 7) ^ ROTR(x, 18) ^ (x >> 3);
}

static inline uint32_t SIGMA1(uint32_t x) {
    return ROTR(x, 17) ^ ROTR(x, 19) ^ (x >> 10);
}

// Load constants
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

// Initialize SHA256 context
void sha256_init(SHA256_CTX *ctx) {
    ctx->datalen = 0;
    ctx->bitlen = 0;

    // Initial hash values
    ctx->state[0] = 0x6a09e667;
    ctx->state[1] = 0xbb67ae85;
    ctx->state[2] = 0x3c6ef372;
    ctx->state[3] = 0xa54ff53a;
    ctx->state[4] = 0x510e527f;
    ctx->state[5] = 0x9b05688c;
    ctx->state[6] = 0x1f83d9ab;
    ctx->state[7] = 0x5be0cd19;
}

// Process the input data
void sha256_update(SHA256_CTX *ctx, const uint8_t data[], size_t len) {
    for (size_t i = 0; i < len; ++i) {
        ctx->data[ctx->datalen] = data[i];
        ctx->datalen++;
        if (ctx->datalen == BLOCK_SIZE) {
            // Process block
            uint32_t m[16];
            for (size_t j = 0; j < 16; ++j)
                m[j] = (ctx->data[j*4] << 24) | (ctx->data[j*4 + 1] << 16) |
                        (ctx->data[j*4 + 2] << 8) | ctx->data[j*4 + 3];

            // Hash computation
            uint32_t a = ctx->state[0];
            uint32_t b = ctx->state[1];
            uint32_t c = ctx->state[2];
            uint32_t d = ctx->state[3];
            uint32_t e = ctx->state[4];
            uint32_t f = ctx->state[5];
            uint32_t g = ctx->state[6];
            uint32_t h = ctx->state[7];

            for (size_t j = 0; j < 64; ++j) {
                uint32_t temp1 = h + SIGMA1(e) + CH(e, f, g) + k[j] +
                                 (j < 16 ? m[j] : 0);
                uint32_t temp2 = SIGMA0(a) + MAJ(a, b, c);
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

// Finalize hashing
void sha256_final(SHA256_CTX *ctx, uint8_t hash[]) {
    uint32_t i = ctx->datalen;

    // Pad the input
    if (i < 56) {
        ctx->data[i++] = 0x80;
        while (i < 56)
            ctx->data[i++] = 0;
    } else {
        ctx->data[i++] = 0x80;
        while (i < BLOCK_SIZE)
            ctx->data[i++] = 0;
        sha256_update(ctx, ctx->data, BLOCK_SIZE);
        memset(ctx->data, 0, 56);
    }

    // Append length in bits
    ctx->bitlen += ctx->datalen * 8;
    ctx->data[56] = (ctx->bitlen >> 56) & 0xFF;
    ctx->data[57] = (ctx->bitlen >> 48) & 0xFF;
    ctx->data[58] = (ctx->bitlen >> 40) & 0xFF;
    ctx->data[59] = (ctx->bitlen >> 32) & 0xFF;
    ctx->data[60] = (ctx->bitlen >> 24) & 0xFF;
    ctx->data[61] = (ctx->bitlen >> 16) & 0xFF;
    ctx->data[62] = (ctx->bitlen >> 8) & 0xFF;
    ctx->data[63] = ctx->bitlen & 0xFF;
    sha256_update(ctx, ctx->data, BLOCK_SIZE);

    // Output the resulting hash
    for (i = 0; i < 8; i++) {
        hash[i*4] = (ctx->state[i] >> 24) & 0xFF;
        hash[i*4 + 1] = (ctx->state[i] >> 16) & 0xFF;
        hash[i*4 + 2] = (ctx->state[i] >> 8) & 0xFF;
        hash[i*4 + 3] = ctx->state[i] & 0xFF;
    }
}

// Convert hash to hex string
void to_hex_string(const uint8_t hash[], char outputBuffer[]) {
    for (int i = 0; i < HASH_SIZE; i++) {
        sprintf(&outputBuffer[i * 2], "%02x", hash[i]);
    }
}

int main() {
    SHA256_CTX ctx;
    uint8_t hash[HASH_SIZE];
    
    sha256_init(&ctx);
    
    const char *input = "Hello, World!";
    sha256_update(&ctx, (const uint8_t*)input, strlen(input));
    sha256_final(&ctx, hash);
    
    char outputBuffer[HASH_SIZE * 2 + 1] = {0};
    to_hex_string(hash, outputBuffer);
    
    printf("SHA256 hash of '%s': %s\n", input, outputBuffer);
    
    return 0;
}