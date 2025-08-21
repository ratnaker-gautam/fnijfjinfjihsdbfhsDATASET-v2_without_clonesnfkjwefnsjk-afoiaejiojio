//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define HASH_SIZE 32 // Size of hash output (256 bits)
#define BLOCK_SIZE 64 // Size of each block (512 bits)

typedef struct {
    uint32_t state[8]; // State variables for the hash calculation
    uint64_t bitlen;   // Length of input data in bits
    uint8_t data[BLOCK_SIZE]; // Data buffer for input
    uint32_t datalen;  // Current length of data
} SHA256_CTX;

// SHA256 constants
const uint32_t k[64] = {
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
    0x19b4c79a, 0x1e376c48, 0x2748774c, 0x34b0bcb5,
    0x391c0cb3, 0x4ed8aa11, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
    0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

// Initialize the SHA256 context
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

// Perform the SHA256 transformation on a single block
void sha256_transform(SHA256_CTX *ctx, const uint8_t data[]) {
    uint32_t m[64];
    uint32_t a, b, c, d, e, f, g, h;
    int t;

    // Generate message schedule
    for (t = 0; t < 16; t++)
        m[t] = (data[t * 4] << 24) | (data[t * 4 + 1] << 16) | (data[t * 4 + 2] << 8) | data[t * 4 + 3];
        
    for (t = 16; t < 64; t++)
        m[t] = m[t - 16] + (m[t - 15] >> 7 | m[t - 15] << (32 - 7)) + (m[t - 15] >> 18 | m[t - 15] << (32 - 18)) + (m[t - 15] >> 3) + m[t - 7] + (m[t - 2] >> 17 | m[t - 2] << (32 - 17)) + (m[t - 2] >> 19 | m[t - 2] << (32 - 19)) + (m[t - 2] >> 10);
        
    // Initialize working variables
    a = ctx->state[0];
    b = ctx->state[1];
    c = ctx->state[2];
    d = ctx->state[3];
    e = ctx->state[4];
    f = ctx->state[5];
    g = ctx->state[6];
    h = ctx->state[7];

    // Main loop
    for (t = 0; t < 64; t++) {
        uint32_t T1 = h + (e >> 6 | e << (32 - 6)) + ((e & f) ^ (~e & g)) + k[t] + m[t];
        uint32_t T2 = (a >> 2 | a << (32 - 2)) + ((a & b) ^ (a & c) ^ (b & c));

        h = g;
        g = f;
        f = e;
        e = d + T1;
        d = c;
        c = b;
        b = a;
        a = T1 + T2;
    }

    // Update hash state
    ctx->state[0] += a;
    ctx->state[1] += b;
    ctx->state[2] += c;
    ctx->state[3] += d;
    ctx->state[4] += e;
    ctx->state[5] += f;
    ctx->state[6] += g;
    ctx->state[7] += h;
}

// Update SHA256 context with new data
void sha256_update(SHA256_CTX *ctx, const uint8_t data[], size_t len) {
    for (size_t i = 0; i < len; i++) {
        ctx->data[ctx->datalen++] = data[i];
        if (ctx->datalen == BLOCK_SIZE) {
            sha256_transform(ctx, ctx->data);
            ctx->bitlen += BLOCK_SIZE * 8;
            ctx->datalen = 0;
        }
    }
}

// Finalize hash and produce output
void sha256_final(SHA256_CTX *ctx, uint8_t hash[]) {
    // Pad the last block
    ctx->bitlen += ctx->datalen * 8;
    ctx->data[ctx->datalen++] = 0x80; // Append the bit '1'
    
    if (ctx->datalen > BLOCK_SIZE - 8) {
        while (ctx->datalen < BLOCK_SIZE)
            ctx->data[ctx->datalen++] = 0;
        sha256_transform(ctx, ctx->data);
        ctx->datalen = 0;
    }
    
    while (ctx->datalen < BLOCK_SIZE - 8)
        ctx->data[ctx->datalen++] = 0;

    // Append the length in bits
    ctx->data[56] = (ctx->bitlen >> 56) & 0xff;
    ctx->data[57] = (ctx->bitlen >> 48) & 0xff;
    ctx->data[58] = (ctx->bitlen >> 40) & 0xff;
    ctx->data[59] = (ctx->bitlen >> 32) & 0xff;
    ctx->data[60] = (ctx->bitlen >> 24) & 0xff;
    ctx->data[61] = (ctx->bitlen >> 16) & 0xff;
    ctx->data[62] = (ctx->bitlen >> 8) & 0xff;
    ctx->data[63] = (ctx->bitlen) & 0xff;
    
    sha256_transform(ctx, ctx->data);
    
    // Copy final hash value to output
    for (int i = 0; i < 8; i++) {
        hash[i * 4] = (ctx->state[i] >> 24) & 0xFF;
        hash[i * 4 + 1] = (ctx->state[i] >> 16) & 0xFF;
        hash[i * 4 + 2] = (ctx->state[i] >> 8) & 0xFF;
        hash[i * 4 + 3] = (ctx->state[i]) & 0xFF;
    }
}

// Helper function to print bytes as hex
void print_hash(uint8_t hash[]) {
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int main() {
    const char *input_data = "Hello, World!";
    uint8_t hash[HASH_SIZE];
    
    SHA256_CTX ctx;
    sha256_init(&ctx);
    sha256_update(&ctx, (const uint8_t *)input_data, strlen(input_data));
    sha256_final(&ctx, hash);
    
    printf("SHA256(\"%s\") = ", input_data);
    print_hash(hash);
    
    return 0;
}