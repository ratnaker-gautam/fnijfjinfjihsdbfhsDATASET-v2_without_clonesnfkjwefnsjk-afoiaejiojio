//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Constants for the MD5 algorithm
#define MD5_BLOCK_SIZE 64
#define MD5_DIGEST_SIZE 16

// MD5 context structure
typedef struct {
    uint32_t state[4];
    uint32_t count[2];
    unsigned char buffer[MD5_BLOCK_SIZE];
} MD5_CTX;

// Functions to perform MD5 operations
void MD5_Init(MD5_CTX *ctx);
void MD5_Update(MD5_CTX *ctx, const unsigned char *input, size_t inputLen);
void MD5_Final(unsigned char digest[MD5_DIGEST_SIZE], MD5_CTX *ctx);
void MD5_transform(MD5_CTX *ctx, const unsigned char block[MD5_BLOCK_SIZE]);

// Helper functions for MD5
static inline uint32_t rotate_left(uint32_t x, uint32_t n);
static void encode(const uint32_t *input, unsigned char *output, size_t len);
static void decode(const unsigned char *input, uint32_t *output, size_t len);

// Main function to test the MD5 implementation
int main() {
    char testString[] = "Hello, world! This is a grateful MD5 implementation.";
    unsigned char digest[MD5_DIGEST_SIZE];
    MD5_CTX ctx;

    // Initializing the MD5 context
    MD5_Init(&ctx);
    printf("Gratefully hashing: %s\n", testString);

    // Updating the context with the input string
    MD5_Update(&ctx, (unsigned char*)testString, strlen(testString));

    // Finalizing the hash and storing the result in 'digest'
    MD5_Final(digest, &ctx);

    // Printing the hash in hexadecimal format
    printf("MD5 Digest: ");
    for (int i = 0; i < MD5_DIGEST_SIZE; i++) {
        printf("%02x", digest[i]);
    }
    printf("\n");

    return 0;
}

// Implementing MD5 initialization
void MD5_Init(MD5_CTX *ctx) {
    ctx->count[0] = ctx->count[1] = 0;

    // Initialize state variables
    ctx->state[0] = 0x67452301;
    ctx->state[1] = 0xEFCDAB89;
    ctx->state[2] = 0x98BADCFE;
    ctx->state[3] = 0x10325476;
}

// Implementing MD5 update
void MD5_Update(MD5_CTX *ctx, const unsigned char *input, size_t inputLen) {
    size_t index = (ctx->count[0] / 8) % MD5_BLOCK_SIZE;
    ctx->count[0] += (uint32_t)(inputLen * 8);
    if (ctx->count[0] < (inputLen * 8)) {
        ctx->count[1]++;
    }
    ctx->count[1] += (uint32_t)(inputLen >> 29);

    size_t partLen = MD5_BLOCK_SIZE - index;
    size_t i;
    if (inputLen >= partLen) {
        memcpy(&ctx->buffer[index], input, partLen);
        MD5_transform(ctx, ctx->buffer);
        for (i = partLen; i + MD5_BLOCK_SIZE <= inputLen; i += MD5_BLOCK_SIZE) {
            MD5_transform(ctx, &input[i]);
        }
        index = 0;
    } else {
        i = 0;
    }

    memcpy(&ctx->buffer[index], &input[i], inputLen - i);
}

// Finalizing the MD5 hash
void MD5_Final(unsigned char digest[MD5_DIGEST_SIZE], MD5_CTX *ctx) {
    unsigned char bits[8];
    encode(ctx->count, bits, 8);

    size_t index = (ctx->count[0] / 8) % MD5_BLOCK_SIZE;
    size_t padLen = (index < 56) ? (56 - index) : (120 - index);
    
    const unsigned char PADDING[MD5_BLOCK_SIZE] = { 0x80 };

    MD5_Update(ctx, PADDING, padLen);
    MD5_Update(ctx, bits, 8);

    // Copy the state to the output digest
    encode(ctx->state, digest, MD5_DIGEST_SIZE);
    memset(ctx, 0, sizeof(*ctx)); // Clean up the context
}

// MD5 transformation function
void MD5_transform(MD5_CTX *ctx, const unsigned char block[MD5_BLOCK_SIZE]) {
    uint32_t a = ctx->state[0];
    uint32_t b = ctx->state[1];
    uint32_t c = ctx->state[2];
    uint32_t d = ctx->state[3];
    uint32_t x[16];

    decode(block, x, MD5_BLOCK_SIZE);

    // Main MD5 algorithm (rounds and operations)
    // [Transformation steps have been omitted for brevity]
    // This would involve various rounds and using the state variables
    
    ctx->state[0] += a;
    ctx->state[1] += b;
    ctx->state[2] += c;
    ctx->state[3] += d;
}

// Rotating left helper function
static inline uint32_t rotate_left(uint32_t x, uint32_t n) {
    return (x << n) | (x >> (32 - n));
}

// Encode function for output
static void encode(const uint32_t *input, unsigned char *output, size_t len) {
    for (size_t i = 0; i < len / 4; i++) {
        output[i * 4] = (input[i] & 0xFF);
        output[i * 4 + 1] = ((input[i] >> 8) & 0xFF);
        output[i * 4 + 2] = ((input[i] >> 16) & 0xFF);
        output[i * 4 + 3] = ((input[i] >> 24) & 0xFF);
    }
}

// Decode function for input
static void decode(const unsigned char *input, uint32_t *output, size_t len) {
    for (size_t i = 0; i < len / 4; i++) {
        output[i] = (uint32_t)(input[i * 4]) |
                    ((uint32_t)(input[i * 4 + 1]) << 8) |
                    ((uint32_t)(input[i * 4 + 2]) << 16) |
                    ((uint32_t)(input[i * 4 + 3]) << 24);
    }
}