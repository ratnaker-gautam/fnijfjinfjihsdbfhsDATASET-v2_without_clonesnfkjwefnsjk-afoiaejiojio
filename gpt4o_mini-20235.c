//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 64
#define HASH_SIZE 20

typedef struct {
    unsigned int state[5];
    unsigned char buffer[BLOCK_SIZE];
    unsigned int byteCount;
} SHA1Context;

void sha1_init(SHA1Context* ctx) {
    ctx->state[0] = 0x67452301;
    ctx->state[1] = 0xEFCDAB89;
    ctx->state[2] = 0x98BADCFE;
    ctx->state[3] = 0x10325476;
    ctx->state[4] = 0xC3D2E1F0;
    ctx->byteCount = 0;
    memset(ctx->buffer, 0, BLOCK_SIZE);
}

void sha1_transform(SHA1Context* ctx) {
    unsigned int a, b, c, d, e, temp;
    unsigned int W[80];
    int t;

    for (t = 0; t < 16; t++) {
        W[t] = (ctx->buffer[t * 4] << 24) | (ctx->buffer[t * 4 + 1] << 16) |
               (ctx->buffer[t * 4 + 2] << 8) | (ctx->buffer[t * 4 + 3]);
    }
    
    for (t = 16; t < 80; t++) {
        W[t] = (W[t - 3] ^ W[t - 8] ^ W[t - 14] ^ W[t - 16]);
        W[t] = (W[t] << 1) | (W[t] >> 31);
    }

    a = ctx->state[0];
    b = ctx->state[1];
    c = ctx->state[2];
    d = ctx->state[3];
    e = ctx->state[4];

    for (t = 0; t < 80; t++) {
        if (t < 20)
            temp = ((b & c) | (~b & d)) + 0x5A827999 + e + W[t];
        else if (t < 40)
            temp = (b ^ c ^ d) + 0x6ED9EBA1 + e + W[t];
        else if (t < 60)
            temp = ((b & c) | (b & d) | (c & d)) + 0x8F1BBCDC + e + W[t];
        else
            temp = (b ^ c ^ d) + 0xCA62C1D6 + e + W[t];

        e = d;
        d = c;
        c = (b << 30) | (b >> 2);
        b = a;
        a = (temp << 5) | (temp >> 27);
    }

    ctx->state[0] += a;
    ctx->state[1] += b;
    ctx->state[2] += c;
    ctx->state[3] += d;
    ctx->state[4] += e;
}

void sha1_update(SHA1Context* ctx, const unsigned char* data, size_t len) {
    size_t i;

    for (i = 0; i < len; i++) {
        ctx->buffer[ctx->byteCount % BLOCK_SIZE] = data[i];
        ctx->byteCount++;
        if ((ctx->byteCount % BLOCK_SIZE) == 0) {
            sha1_transform(ctx);
        }
    }
}

void sha1_final(SHA1Context* ctx, unsigned char output[HASH_SIZE]) {
    unsigned int i;
    unsigned int byteCount = ctx->byteCount;

    ctx->buffer[byteCount % BLOCK_SIZE] = 0x80;
    if (byteCount % BLOCK_SIZE >= 56) {
        while ((byteCount % BLOCK_SIZE) != 0) {
            ctx->buffer[byteCount % BLOCK_SIZE] = 0;
            byteCount++;
        }
        sha1_transform(ctx);
        memset(ctx->buffer, 0, BLOCK_SIZE - 4);
    } else {
        memset(ctx->buffer + (byteCount % BLOCK_SIZE) + 1, 0, BLOCK_SIZE - (byteCount % BLOCK_SIZE) - 9);
    }

    byteCount *= 8;
    ctx->buffer[56] = (byteCount >> 24) & 0xFF;
    ctx->buffer[57] = (byteCount >> 16) & 0xFF;
    ctx->buffer[58] = (byteCount >> 8) & 0xFF;
    ctx->buffer[59] = byteCount & 0xFF;

    sha1_transform(ctx);

    for (i = 0; i < 5; i++) {
        output[i * 4] = (ctx->state[i] >> 24) & 0xFF;
        output[i * 4 + 1] = (ctx->state[i] >> 16) & 0xFF;
        output[i * 4 + 2] = (ctx->state[i] >> 8) & 0xFF;
        output[i * 4 + 3] = ctx->state[i] & 0xFF;
    }
}

void print_hash(unsigned char hash[HASH_SIZE]) {
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int main() {
    SHA1Context ctx;
    unsigned char hash[HASH_SIZE];
    const char* message = "Hello, world! This is a SHA-1 hash test.";
    
    sha1_init(&ctx);
    sha1_update(&ctx, (unsigned char*)message, strlen(message));
    sha1_final(&ctx, hash);

    printf("Input Message: \"%s\"\n", message);
    printf("SHA-1 Hash: ");
    print_hash(hash);
    
    return 0;
}