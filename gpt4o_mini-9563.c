//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Constants for the SHA-256 Algorithm
#define SHA256_BLOCK_SIZE 32
#define SHA256_HASH_SIZE 64

// SHA-256 context structure
typedef struct {
    uint32_t h[8];
    uint32_t count[2];
    uint8_t buffer[64];
} SHA256_CTX;

// Helper functions for the SHA-256 algorithm
void sha256_transform(SHA256_CTX *ctx, const uint8_t data[]);
void sha256_init(SHA256_CTX *ctx);
void sha256_update(SHA256_CTX *ctx, const uint8_t *data, size_t len);
void sha256_final(SHA256_CTX *ctx, uint8_t hash[]);

// SHA-256 utility functions
uint32_t rightRotate(uint32_t value, uint32_t amount);
void sha256_process(SHA256_CTX *ctx);
void print_hash(uint8_t hash[]);

// Main function for the hash program
int main() {
    SHA256_CTX ctx;
    uint8_t hash[SHA256_HASH_SIZE];
    char input[256];

    printf("Enter a string to hash with SHA-256: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    sha256_init(&ctx);
    sha256_update(&ctx, (uint8_t *)input, strlen(input));
    sha256_final(&ctx, hash);

    printf("SHA-256 Hash: ");
    print_hash(hash);
    return 0;
}

// SHA-256 initialization function
void sha256_init(SHA256_CTX *ctx) {
    ctx->h[0] = 0x6a09e667;
    ctx->h[1] = 0xbb67ae85;
    ctx->h[2] = 0x3c6ef372;
    ctx->h[3] = 0xa54ff53a;
    ctx->h[4] = 0x510e527f;
    ctx->h[5] = 0x9b05688c;
    ctx->h[6] = 0x1f83d9ab;
    ctx->h[7] = 0x5be0cd19;

    ctx->count[0] = 0;
    ctx->count[1] = 0;
}

// Update SHA-256 context with new data
void sha256_update(SHA256_CTX *ctx, const uint8_t *data, size_t len) {
    size_t i, j;

    j = (ctx->count[0] >> 3) & 63;
    if ((ctx->count[0] += (len << 3)) < (len << 3)) {
        ctx->count[1]++;
    }
    ctx->count[1] += (len >> 29);

    for (i = 0; i < len; i++) {
        ctx->buffer[j++] = data[i];
        if (j == 64) {
            sha256_process(ctx);
            j = 0;
        }
    }
}

// Finalize the SHA-256 hash
void sha256_final(SHA256_CTX *ctx, uint8_t hash[]) {
    uint32_t i, j;

    i = (ctx->count[0] >> 3) & 63;
    ctx->buffer[i++] = 0x80;
    if (i > 56) {
        memset(&ctx->buffer[i], 0, 64 - i);
        sha256_process(ctx);
        i = 0;
    }
    memset(&ctx->buffer[i], 0, 56 - i);
    
    ctx->buffer[56] = (ctx->count[1] >> 24) & 0xff;
    ctx->buffer[57] = (ctx->count[1] >> 16) & 0xff;
    ctx->buffer[58] = (ctx->count[1] >> 8) & 0xff;
    ctx->buffer[59] = ctx->count[1] & 0xff;
    ctx->buffer[60] = (ctx->count[0] >> 24) & 0xff;
    ctx->buffer[61] = (ctx->count[0] >> 16) & 0xff;
    ctx->buffer[62] = (ctx->count[0] >> 8) & 0xff;
    ctx->buffer[63] = ctx->count[0] & 0xff;

    sha256_process(ctx);

    for (i = 0; i < 8; i++) {
        hash[i * 4 + 0] = (ctx->h[i] >> 24) & 0xff;
        hash[i * 4 + 1] = (ctx->h[i] >> 16) & 0xff;
        hash[i * 4 + 2] = (ctx->h[i] >> 8) & 0xff;
        hash[i * 4 + 3] = ctx->h[i] & 0xff;
    }
}

// Process the input buffer
void sha256_process(SHA256_CTX *ctx) {
    uint32_t a, b, c, d, e, f, g, h, temp1, temp2, W[64];
    uint32_t i, j, t;

    for (i = 0; i < 16; ++i) {
        W[i] = (ctx->buffer[i * 4] << 24) | (ctx->buffer[i * 4 + 1] << 16) |
               (ctx->buffer[i * 4 + 2] << 8) | (ctx->buffer[i * 4 + 3]);
    }
    for (; i < 64; ++i) {
        W[i] = rightRotate(W[i - 2], 17) ^ rightRotate(W[i - 2], 19) ^ (W[i - 2] >> 10);
        W[i] += W[i - 7] + rightRotate(W[i - 15], 7) ^ rightRotate(W[i - 15], 18) ^ (W[i - 15] >> 3);
        W[i] += W[i - 16];
    }

    a = ctx->h[0];
    b = ctx->h[1];
    c = ctx->h[2];
    d = ctx->h[3];
    e = ctx->h[4];
    f = ctx->h[5];
    g = ctx->h[6];
    h = ctx->h[7];

    for (i = 0; i < 64; ++i) {
        temp1 = h + (rightRotate(e, 6) ^ rightRotate(e, 11) ^ rightRotate(e, 25)) +
                ((e & f) ^ (~e & g)) + 0x428a2f98 + W[i];
        temp2 = (rightRotate(a, 2) ^ rightRotate(a, 13) ^ rightRotate(a, 22)) +
                ((a & b) ^ (a & c) ^ (b & c));
        h = g; g = f; f = e;
        e = d + temp1;
        d = c; c = b; b = a;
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

// Rotate right helper function
uint32_t rightRotate(uint32_t value, uint32_t amount) {
    return (value >> amount) | (value << (32 - amount));
}

// Print the final hash in hexadecimal format
void print_hash(uint8_t hash[]) {
    for (int i = 0; i < SHA256_BLOCK_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}