//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

// Define constants for the hash function
#define BLOCK_SIZE 64
#define HASH_SIZE 20
#define ROTATE_LEFT(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

// Hash state structure
typedef struct {
    uint32_t h[5]; // Hash value
    uint64_t total_length; // Total length of input message in bits
    uint8_t block[BLOCK_SIZE]; // Message block
    size_t block_bytes; // Number of bytes in the block
} SHA1_CTX;

// Function prototypes
void sha1_init(SHA1_CTX *ctx);
void sha1_update(SHA1_CTX *ctx, const uint8_t *data, size_t len);
void sha1_final(SHA1_CTX *ctx, uint8_t hash[HASH_SIZE]);
void sha1_transform(SHA1_CTX *ctx, const uint8_t *data);
void print_hash(const uint8_t hash[HASH_SIZE]);

// Initialization of SHA-1 context
void sha1_init(SHA1_CTX *ctx) {
    ctx->h[0] = 0x67452301;
    ctx->h[1] = 0xEFCDAB89;
    ctx->h[2] = 0x98BADCFE;
    ctx->h[3] = 0x10325476;
    ctx->h[4] = 0xC3D2E1F0;
    ctx->total_length = 0;
    ctx->block_bytes = 0;
}

// Update SHA-1 state with new data
void sha1_update(SHA1_CTX *ctx, const uint8_t *data, size_t len) {
    ctx->total_length += len * 8;

    while (len > 0) {
        size_t to_copy = (ctx->block_bytes < BLOCK_SIZE) ? BLOCK_SIZE - ctx->block_bytes : 0;
        if (len < to_copy) {
            to_copy = len;
        }

        memcpy(ctx->block + ctx->block_bytes, data, to_copy);
        ctx->block_bytes += to_copy;
        data += to_copy;
        len -= to_copy;

        if (ctx->block_bytes == BLOCK_SIZE) {
            sha1_transform(ctx, ctx->block);
            ctx->block_bytes = 0;
        }
    }
}

// Finalize the SHA-1 hash
void sha1_final(SHA1_CTX *ctx, uint8_t hash[HASH_SIZE]) {
    ctx->block[ctx->block_bytes++] = 0x80;

    if (ctx->block_bytes > 56) {
        while (ctx->block_bytes < BLOCK_SIZE) {
            ctx->block[ctx->block_bytes++] = 0;
        }
        sha1_transform(ctx, ctx->block);
        ctx->block_bytes = 0;
    }

    while (ctx->block_bytes < 56) {
        ctx->block[ctx->block_bytes++] = 0;
    }

    // Append the total length
    for (int i = 0; i < 8; i++) {
        ctx->block[56 + i] = (ctx->total_length >> (56 - i * 8)) & 0xFF;
    }

    sha1_transform(ctx, ctx->block);

    for (int i = 0; i < HASH_SIZE / 4; i++) {
        for (int j = 0; j < 4; j++) {
            hash[i * 4 + j] = (ctx->h[i] >> (24 - j * 8)) & 0xFF;
        }
    }
}

// SHA-1 transformation function
void sha1_transform(SHA1_CTX *ctx, const uint8_t *data) {
    uint32_t w[80];
    for (int i = 0; i < 16; i++) {
        w[i] = (data[i * 4] << 24) | (data[i * 4 + 1] << 16) | (data[i * 4 + 2] << 8) | data[i * 4 + 3];
    }
    for (int i = 16; i < 80; i++) {
        w[i] = ROTATE_LEFT(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
    }

    uint32_t a = ctx->h[0];
    uint32_t b = ctx->h[1];
    uint32_t c = ctx->h[2];
    uint32_t d = ctx->h[3];
    uint32_t e = ctx->h[4];

    for (int i = 0; i < 80; i++) {
        uint32_t f, k;
        if (i < 20) {
            f = (b & c) | ((~b) & d);
            k = 0x5A827999;
        } else if (i < 40) {
            f = b ^ c ^ d;
            k = 0x6ED9EBA1;
        } else if (i < 60) {
            f = (b & c) | (b & d) | (c & d);
            k = 0x8F1BBCDC;
        } else {
            f = b ^ c ^ d;
            k = 0xCA62C1D6;
        }

        uint32_t temp = ROTATE_LEFT(a, 5) + f + e + k + w[i];
        e = d;
        d = c;
        c = ROTATE_LEFT(b, 30);
        b = a;
        a = temp;
    }

    ctx->h[0] += a;
    ctx->h[1] += b;
    ctx->h[2] += c;
    ctx->h[3] += d;
    ctx->h[4] += e;
}

// Print the resulting hash in hexadecimal format
void print_hash(const uint8_t hash[HASH_SIZE]) {
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

// Main function for demonstration
int main() {
    SHA1_CTX ctx;
    uint8_t hash[HASH_SIZE];
    const char *message = "Hello, world! Secure Hash!";
    
    sha1_init(&ctx);
    sha1_update(&ctx, (const uint8_t *)message, strlen(message));
    sha1_final(&ctx, hash);

    printf("SHA-1 hash of \"%s\": ", message);
    print_hash(hash);

    return 0;
}