//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define BLOCK_SIZE 64
#define DIGEST_SIZE 32

typedef struct {
    uint32_t state[8]; // To hold intermediate hash values
    uint32_t count[2]; // To count the number of bits
    unsigned char buffer[BLOCK_SIZE]; // Buffer for input data
} SHA256_CTX;

// Function prototypes
void sha256_init(SHA256_CTX *ctx);
void sha256_update(SHA256_CTX *ctx, const unsigned char *data, size_t len);
void sha256_final(SHA256_CTX *ctx, unsigned char *digest);
static void sha256_transform(SHA256_CTX *ctx, const unsigned char *data);
static void sha256_pad(SHA256_CTX *ctx);
static inline uint32_t right_rotate(uint32_t value, uint32_t n);
static inline uint32_t sha256_k(int index);
static void to_hex_string(const unsigned char *digest, char *output, size_t size);

// Main function for demonstration
int main() {
    SHA256_CTX ctx;
    unsigned char digest[DIGEST_SIZE];
    char output[DIGEST_SIZE * 2 + 1]; // For hex representation
    const char *input = "Hello, World!";

    sha256_init(&ctx);
    sha256_update(&ctx, (const unsigned char *)input, strlen(input));
    sha256_final(&ctx, digest);
    to_hex_string(digest, output, sizeof(output));

    printf("SHA-256 of \"%s\": %s\n", input, output);
    return 0;
}

void sha256_init(SHA256_CTX *ctx) {
    ctx->state[0] = 0x6a09e667;
    ctx->state[1] = 0xbb67ae85;
    ctx->state[2] = 0x3c6ef372;
    ctx->state[3] = 0xa54ff53a;
    ctx->state[4] = 0x510e527f;
    ctx->state[5] = 0x9b05688c;
    ctx->state[6] = 0x1f83d9ab;
    ctx->state[7] = 0x5be0cd19;

    ctx->count[0] = 0;
    ctx->count[1] = 0;
}

void sha256_update(SHA256_CTX *ctx, const unsigned char *data, size_t len) {
    size_t fill = BLOCK_SIZE - (ctx->count[0] % BLOCK_SIZE);
    ctx->count[0] += len << 3;

    if (ctx->count[0] < (len << 3)) {
        ctx->count[1]++;
    }
    ctx->count[1] += len >> 29;

    if (len >= fill) {
        memcpy(ctx->buffer + (BLOCK_SIZE - fill), data, fill);
        sha256_transform(ctx, ctx->buffer);
        data += fill;
        len -= fill;

        while (len >= BLOCK_SIZE) {
            sha256_transform(ctx, data);
            data += BLOCK_SIZE;
            len -= BLOCK_SIZE;
        }
        memcpy(ctx->buffer, data, len);
    } else {
        memcpy(ctx->buffer + (BLOCK_SIZE - fill), data, len);
    }
}

void sha256_final(SHA256_CTX *ctx, unsigned char *digest) {
    sha256_pad(ctx);
    for (int i = 0; i < 8; i++) {
        digest[i * 4 + 0] = (ctx->state[i] >> 24) & 0xff;
        digest[i * 4 + 1] = (ctx->state[i] >> 16) & 0xff;
        digest[i * 4 + 2] = (ctx->state[i] >> 8) & 0xff;
        digest[i * 4 + 3] = ctx->state[i] & 0xff;
    }
}

static void sha256_transform(SHA256_CTX *ctx, const unsigned char *data) {
    // Initialize working variables
    uint32_t a = ctx->state[0];
    uint32_t b = ctx->state[1];
    uint32_t c = ctx->state[2];
    uint32_t d = ctx->state[3];
    uint32_t e = ctx->state[4];
    uint32_t f = ctx->state[5];
    uint32_t g = ctx->state[6];
    uint32_t h = ctx->state[7];
    uint32_t w[64];

    // Prepare message schedule
    for (int i = 0; i < 16; i++) {
        w[i] = (data[i * 4] << 24) | (data[i * 4 + 1] << 16) |
               (data[i * 4 + 2] << 8) | (data[i * 4 + 3]);
    }
    for (int i = 16; i < 64; i++) {
        w[i] = w[i - 16] + right_rotate(w[i - 15], 7) +
               w[i - 7] + right_rotate(w[i - 2], 17);
    }

    // Compression function main loop
    for (int i = 0; i < 64; i++) {
        uint32_t t1 = h + right_rotate(e, 6) + ((e & f) ^ (~e & g)) + sha256_k(i) + w[i];
        uint32_t t2 = right_rotate(a, 2) + ((a & b) ^ (a & c) ^ (b & c));

        h = g;
        g = f;
        f = e;
        e = d + t1;
        d = c;
        c = b;
        b = a;
        a = t1 + t2;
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
}

static void sha256_pad(SHA256_CTX *ctx) {
    size_t used_space = ctx->count[0] / 8 % BLOCK_SIZE;
    size_t padding_len = (used_space < 56) ? (56 - used_space) : (120 - used_space);
    unsigned char pad[BLOCK_SIZE] = {0x80};

    sha256_update(ctx, pad, padding_len);
    unsigned long long bit_count = ctx->count[0] - (padding_len * 8);
    unsigned char length[8];
    for (int i = 0; i < 8; i++) {
        length[i] = (bit_count >> (56 - i * 8)) & 0xff;
    }
    sha256_update(ctx, length, 8);
}

static inline uint32_t right_rotate(uint32_t value, uint32_t n) {
    return (value >> n) | (value << (32 - n));
}

static inline uint32_t sha256_k(int index) {
    static const uint32_t k[64] = {
        // First 32 primes 2..61 * 2^1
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

    return k[index];
}

static void to_hex_string(const unsigned char *digest, char *output, size_t size) {
    for (size_t i = 0; i < DIGEST_SIZE; ++i) {
        snprintf(output + (i * 2), size - (i * 2), "%02x", digest[i]);
    }
}