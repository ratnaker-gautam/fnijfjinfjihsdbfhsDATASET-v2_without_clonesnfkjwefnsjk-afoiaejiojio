//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SHA1_BLOCK_SIZE 20
#define SHA1_HASH_SIZE 160
#define LEFTROTATE(x, c) ((x << c) | (x >> (32 - c)))

typedef struct {
    uint32_t h[5]; // SHA-1 Hash values
    uint64_t length; // Message length in bits
    uint8_t buffer[64]; // Buffer for data chunks
    size_t buffer_length; // Length of buffer
} SHA1_CTX;

void sha1_init(SHA1_CTX *ctx) {
    ctx->h[0] = 0x67452301;
    ctx->h[1] = 0xEFCDAB89;
    ctx->h[2] = 0x98BADCFE;
    ctx->h[3] = 0x10325476;
    ctx->h[4] = 0xC3D2E1F0;
    ctx->length = 0;
    ctx->buffer_length = 0;
}

void sha1_update(SHA1_CTX *ctx, const uint8_t *data, size_t len) {
    ctx->length += len * 8;
    size_t i = 0;
    
    while (len > 0) {
        size_t to_copy = (ctx->buffer_length + len < 64) ? len : (64 - ctx->buffer_length);
        memcpy(ctx->buffer + ctx->buffer_length, data + i, to_copy);
        ctx->buffer_length += to_copy;
        len -= to_copy;
        i += to_copy;

        if (ctx->buffer_length == 64) {
            // Process the buffer
            uint32_t w[80] = {0};
            for (size_t j = 0; j < 16; j++) {
                w[j] = (ctx->buffer[j * 4] << 24) | (ctx->buffer[j * 4 + 1] << 16) |
                       (ctx->buffer[j * 4 + 2] << 8) | (ctx->buffer[j * 4 + 3]);
            }

            for (size_t j = 16; j < 80; j++) {
                w[j] = LEFTROTATE(w[j-3] ^ w[j-8] ^ w[j-14] ^ w[j-16], 1);
            }

            uint32_t a = ctx->h[0];
            uint32_t b = ctx->h[1];
            uint32_t c = ctx->h[2];
            uint32_t d = ctx->h[3];
            uint32_t e = ctx->h[4];

            for (size_t j = 0; j < 80; j++) {
                uint32_t f;
                size_t k;

                if (j < 20) {
                    f = (b & c) | ((~b) & d);
                    k = 0x5A827999;
                } else if (j < 40) {
                    f = b ^ c ^ d;
                    k = 0x6ED9EBA1;
                } else if (j < 60) {
                    f = (b & c) | (b & d) | (c & d);
                    k = 0x8F1BBCDC;
                } else {
                    f = b ^ c ^ d;
                    k = 0xCA62C1D6;
                }

                uint32_t temp = LEFTROTATE(a, 5) + f + e + k + w[j];
                e = d;
                d = c;
                c = LEFTROTATE(b, 30);
                b = a;
                a = temp;
            }

            ctx->h[0] += a;
            ctx->h[1] += b;
            ctx->h[2] += c;
            ctx->h[3] += d;
            ctx->h[4] += e;

            ctx->buffer_length = 0;
        }
    }
}

void sha1_final(SHA1_CTX *ctx, uint8_t *hash) {
    ctx->buffer[ctx->buffer_length++] = 0x80;
    
    if (ctx->buffer_length > 56) {
        memset(ctx->buffer + ctx->buffer_length, 0, 64 - ctx->buffer_length);
        sha1_update(ctx, ctx->buffer, 64);
        ctx->buffer_length = 0;
    }
    
    memset(ctx->buffer + ctx->buffer_length, 0, 56 - ctx->buffer_length);
    
    // Append length
    ctx->buffer[56] = (ctx->length >> 56) & 0xFF;
    ctx->buffer[57] = (ctx->length >> 48) & 0xFF;
    ctx->buffer[58] = (ctx->length >> 40) & 0xFF;
    ctx->buffer[59] = (ctx->length >> 32) & 0xFF;
    ctx->buffer[60] = (ctx->length >> 24) & 0xFF;
    ctx->buffer[61] = (ctx->length >> 16) & 0xFF;
    ctx->buffer[62] = (ctx->length >> 8) & 0xFF;
    ctx->buffer[63] = ctx->length & 0xFF;

    sha1_update(ctx, ctx->buffer, 64);
    
    for (size_t i = 0; i < 5; i++) {
        hash[i * 4] = (ctx->h[i] >> 24) & 0xFF;
        hash[i * 4 + 1] = (ctx->h[i] >> 16) & 0xFF;
        hash[i * 4 + 2] = (ctx->h[i] >> 8) & 0xFF;
        hash[i * 4 + 3] = ctx->h[i] & 0xFF;
    }
}

void print_hash(const uint8_t *hash) {
    for (size_t i = 0; i < SHA1_BLOCK_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int main() {
    SHA1_CTX ctx;
    uint8_t hash[SHA1_BLOCK_SIZE];
    const char *input = "Hello, world!";
    
    sha1_init(&ctx);
    sha1_update(&ctx, (uint8_t *)input, strlen(input));
    sha1_final(&ctx, hash);

    printf("SHA-1 hash of \"%s\": ", input);
    print_hash(hash);
    
    return 0;
}