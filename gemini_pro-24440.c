//GEMINI-pro DATASET v1.0 Category: Cryptographic hash function ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define BLOCK_SIZE 64

typedef struct {
    uint32_t h0, h1, h2, h3;
    uint64_t len;
} sha256_ctx;

static void init_sha256(sha256_ctx *ctx) {
    ctx->h0 = 0x6a09e667;
    ctx->h1 = 0xbb67ae85;
    ctx->h2 = 0x3c6ef372;
    ctx->h3 = 0xa54ff53a;
    ctx->len = 0;
}

static void update_sha256(sha256_ctx *ctx, const void *data, size_t len) {
    uint8_t *p = (uint8_t *)data;
    while (len >= BLOCK_SIZE) {
        for (size_t i = 0; i < BLOCK_SIZE; i += 4) {
            ctx->h0 += (p[i] << 24) | (p[i+1] << 16) | (p[i+2] << 8) | p[i+3];
            ctx->h1 += (p[i+4] << 24) | (p[i+5] << 16) | (p[i+6] << 8) | p[i+7];
            ctx->h2 += (p[i+8] << 24) | (p[i+9] << 16) | (p[i+10] << 8) | p[i+11];
            ctx->h3 += (p[i+12] << 24) | (p[i+13] << 16) | (p[i+14] << 8) | p[i+15];
        }
        p += BLOCK_SIZE;
        len -= BLOCK_SIZE;
    }
    ctx->len += len;
}

static void finalize_sha256(sha256_ctx *ctx, uint8_t *digest) {
    uint64_t len = ctx->len;
    uint8_t buf[BLOCK_SIZE];
    memset(buf, 0x80, len % BLOCK_SIZE + 1);
    update_sha256(ctx, buf, len % BLOCK_SIZE + 1);
    while (ctx->len % BLOCK_SIZE != 56) {
        memset(buf, 0, BLOCK_SIZE);
        update_sha256(ctx, buf, BLOCK_SIZE);
    }
    memset(buf, 0, BLOCK_SIZE);
    buf[56] = (len >> 56) & 0xff;
    buf[57] = (len >> 48) & 0xff;
    buf[58] = (len >> 40) & 0xff;
    buf[59] = (len >> 32) & 0xff;
    buf[60] = (len >> 24) & 0xff;
    buf[61] = (len >> 16) & 0xff;
    buf[62] = (len >> 8) & 0xff;
    buf[63] = len & 0xff;
    update_sha256(ctx, buf, BLOCK_SIZE);
    memcpy(digest, &ctx->h0, 4);
    memcpy(digest+4, &ctx->h1, 4);
    memcpy(digest+8, &ctx->h2, 4);
    memcpy(digest+12, &ctx->h3, 4);
}

int main(void) {
    sha256_ctx ctx;
    uint8_t digest[32];
    const char *msg = "The quick brown fox jumps over the lazy dog";
    init_sha256(&ctx);
    update_sha256(&ctx, msg, strlen(msg));
    finalize_sha256(&ctx, digest);
    for (int i = 0; i < 32; i++) {
        printf("%02x", digest[i]);
    }
    printf("\n");
    return 0;
}