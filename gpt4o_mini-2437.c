//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SHA256_BLOCK_SIZE 32 // SHA256 outputs a 32 byte digest
#define SHA256_ROUNDS 64 // The number of required rounds for processing

// SHA-256 Constants
static const uint32_t k[SHA256_ROUNDS] = {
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

// Helper functions for operations in SHA256
#define ROTR(x, n) ((x >> n) | (x << (32 - n)))
#define CH(x, y, z) ((x & y) ^ (~x & z))
#define MAJ(x, y, z) ((x & y) ^ (x & z) ^ (y & z))
#define SIGMA0(x) (ROTR(x, 2) ^ ROTR(x, 13) ^ ROTR(x, 22))
#define SIGMA1(x) (ROTR(x, 6) ^ ROTR(x, 11) ^ ROTR(x, 25))
#define sigma0(x) (ROTR(x, 7) ^ ROTR(x, 18) ^ (x >> 3))
#define sigma1(x) (ROTR(x, 17) ^ ROTR(x, 19) ^ (x >> 10))

// Structs for SHA256 state management
typedef struct {
    uint32_t state[8];
    uint32_t data_length;
    uint8_t data[64];
} SHA256_CTX;

// Initialize the SHA-256 context
void sha256_init(SHA256_CTX *ctx) {
    ctx->data_length = 0;
    ctx->state[0] = 0x6a09e667;
    ctx->state[1] = 0xbb67ae85;
    ctx->state[2] = 0x3c6ef372;
    ctx->state[3] = 0xa54ff53a;
    ctx->state[4] = 0x510e527f;
    ctx->state[5] = 0x9b05688c;
    ctx->state[6] = 0x1f83d9ab;
    ctx->state[7] = 0x5be0cd19;
}

// A function that processes a single 512-bit chunk
void sha256_transform(SHA256_CTX *ctx, const uint8_t data[]) {
    uint32_t a, b, c, d, e, f, g, h, i, j, t1, t2;
    uint32_t m[64];

    // Prepare the message schedule
    for (i = 0; i < 16; i++) {
        m[i] = ((uint32_t)data[i * 4] << 24) | ((uint32_t)data[i * 4 + 1] << 16) |
                ((uint32_t)data[i * 4 + 2] << 8) | ((uint32_t)data[i * 4 + 3]);
    }
    for (i = 16; i < 64; i++) {
        m[i] = sigma1(m[i - 2]) + m[i - 7] + sigma0(m[i - 15]) + m[i - 16];
    }

    // Initialize working variables to current hash value
    a = ctx->state[0];
    b = ctx->state[1];
    c = ctx->state[2];
    d = ctx->state[3];
    e = ctx->state[4];
    f = ctx->state[5];
    g = ctx->state[6];
    h = ctx->state[7];

    // Main loop for transformation
    for (i = 0; i < SHA256_ROUNDS; i++) {
        t1 = h + SIGMA1(e) + CH(e, f, g) + k[i] + m[i];
        t2 = SIGMA0(a) + MAJ(a, b, c);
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

// Finalize the hash and return the result
void sha256_final(SHA256_CTX *ctx, uint8_t hash[]) {
    unsigned int i;
    
    // Pad the message so its length is congruent to 448 modulo 512
    ctx->data[ctx->data_length] = 0x80;
    ctx->data_length++;
    if (ctx->data_length > 56) {
        memset(ctx->data + ctx->data_length, 0x00, 64 - ctx->data_length);
        sha256_transform(ctx, ctx->data);
        ctx->data_length = 0;
    }
    
    memset(ctx->data + ctx->data_length, 0x00, 56 - ctx->data_length);

    // Append to the end of the buffer the total message length in bits
    uint64_t bit_length = 8 * ctx->data_length; // in bits
    ctx->data[63] = (uint8_t)(bit_length);
    ctx->data[62] = (uint8_t)(bit_length >> 8);
    ctx->data[61] = (uint8_t)(bit_length >> 16);
    ctx->data[60] = (uint8_t)(bit_length >> 24);
    ctx->data[59] = (uint8_t)(bit_length >> 32);
    ctx->data[58] = (uint8_t)(bit_length >> 40);
    ctx->data[57] = (uint8_t)(bit_length >> 48);
    ctx->data[56] = (uint8_t)(bit_length >> 56);

    sha256_transform(ctx, ctx->data);

    // Output the final hash as a byte array
    for (i = 0; i < 8; i++) {
        hash[i * 4]     = (ctx->state[i] >> 24) & 0xFF;
        hash[i * 4 + 1] = (ctx->state[i] >> 16) & 0xFF;
        hash[i * 4 + 2] = (ctx->state[i] >> 8) & 0xFF;
        hash[i * 4 + 3] = (ctx->state[i]) & 0xFF;
    }
}

// Helper function to print the hash in hex format
void sha256_print(const uint8_t hash[]) {
    for (int i = 0; i < SHA256_BLOCK_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

// Main function where hashing is performed
int main() {
    SHA256_CTX ctx;
    uint8_t hash[SHA256_BLOCK_SIZE];
    const char *message = "Hello, World! This is a SHA-256 hash example.";

    sha256_init(&ctx);
    size_t length = strlen(message);
    
    // Process the message input in chunks
    size_t offset = 0;
    while (offset < length) {
        size_t chunk_size = length - offset > 64 ? 64 : length - offset;
        memcpy(ctx.data + ctx.data_length, message + offset, chunk_size);
        ctx.data_length += chunk_size;
        
        // If we have enough data, process it
        if (ctx.data_length == 64) {
            sha256_transform(&ctx, ctx.data);
            ctx.data_length = 0;
        }
        
        offset += chunk_size;
    }

    // Finalize the hashing process
    sha256_final(&ctx, hash);
    
    printf("SHA-256 hash of the input is: ");
    sha256_print(hash);
    
    return 0;
}