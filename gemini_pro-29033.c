//GEMINI-pro DATASET v1.0 Category: Cryptographic hash function ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define BLOCK_SIZE 64
#define DIGEST_SIZE 32

typedef struct {
    uint32_t h[8];
    uint64_t n;
    uint8_t buf[BLOCK_SIZE];
} sha256_ctx;

void sha256_init(sha256_ctx *ctx) {
    ctx->h[0] = 0x6a09e667;
    ctx->h[1] = 0xbb67ae85;
    ctx->h[2] = 0x3c6ef372;
    ctx->h[3] = 0xa54ff53a;
    ctx->h[4] = 0x510e527f;
    ctx->h[5] = 0x9b05688c;
    ctx->h[6] = 0x1f83d9ab;
    ctx->h[7] = 0x5be0cd19;
    ctx->n = 0;
}

void sha256_update(sha256_ctx *ctx, const uint8_t *data, size_t len) {
    size_t i;

    while (len >= BLOCK_SIZE) {
        for (i = 0; i < BLOCK_SIZE; i++) {
            ctx->buf[i] = data[i];
        }
        sha256_compress(ctx->h, ctx->buf);
        ctx->n += BLOCK_SIZE;
        data += BLOCK_SIZE;
        len -= BLOCK_SIZE;
    }

    for (i = 0; i < len; i++) {
        ctx->buf[i] = data[i];
    }
    ctx->n += len;
}

void sha256_final(sha256_ctx *ctx, uint8_t *digest) {
    size_t i;

    ctx->buf[ctx->n] = 0x80;
    ctx->n++;

    if (ctx->n > BLOCK_SIZE - 8) {
        for (i = ctx->n; i < BLOCK_SIZE; i++) {
            ctx->buf[i] = 0;
        }
        sha256_compress(ctx->h, ctx->buf);
        ctx->n = 0;
    }

    for (i = ctx->n; i < BLOCK_SIZE - 8; i++) {
        ctx->buf[i] = 0;
    }

    ctx->buf[BLOCK_SIZE - 8] = (ctx->n * 8) >> 56;
    ctx->buf[BLOCK_SIZE - 7] = (ctx->n * 8) >> 48;
    ctx->buf[BLOCK_SIZE - 6] = (ctx->n * 8) >> 40;
    ctx->buf[BLOCK_SIZE - 5] = (ctx->n * 8) >> 32;
    ctx->buf[BLOCK_SIZE - 4] = (ctx->n * 8) >> 24;
    ctx->buf[BLOCK_SIZE - 3] = (ctx->n * 8) >> 16;
    ctx->buf[BLOCK_SIZE - 2] = (ctx->n * 8) >> 8;
    ctx->buf[BLOCK_SIZE - 1] = (ctx->n * 8);

    sha256_compress(ctx->h, ctx->buf);

    for (i = 0; i < DIGEST_SIZE; i++) {
        digest[i] = (ctx->h[i >> 2] >> (24 - (i % 4) * 8)) & 0xff;
    }
}

void sha256_compress(uint32_t h[8], const uint8_t data[BLOCK_SIZE]) {
    uint32_t w[64];
    uint32_t a, b, c, d, e, f, g, h1;
    uint32_t c0, c1, c2, c3, c4, c5, c6, c7;

    for (int i = 0; i < 16; i++) {
        w[i] = (data[i * 4] << 24) | (data[i * 4 + 1] << 16) | (data[i * 4 + 2] << 8) | data[i * 4 + 3];
    }

    for (int i = 16; i < 64; i++) {
        w[i] = (w[i - 16] << 1) | (w[i - 16] >> 31);
        w[i] = w[i] ^ (w[i - 7] << 1) | (w[i - 7] >> 31);
        w[i] = w[i] ^ (w[i - 2] << 1) | (w[i - 2] >> 31);
    }

    a = h[0];
    b = h[1];
    c = h[2];
    d = h[3];
    e = h[4];
    f = h[5];
    g = h[6];
    h1 = h[7];

    for (int i = 0; i < 64; i++) {
        c0 = (e & f) ^ (~e & g);
        c1 = (h1 & e) ^ (~h1 & f);
        c2 = (h1 & e) ^ (~h1 & d);
        c3 = (d & c) ^ (~d & b);
        c4 = (b & a) ^ (~b & c);
        c5 = (a & b) ^ (~a & d);
        c6 = (h1 & a) ^ (~h1 & b);
        c7 = (a & f) ^ (~a & g);

        c0 += h1;
        c0 += w[i];
        c0 += 0x428a2f98;
        c0 = (c0 << 30) | (c0 >> 2);

        c2 += c0;
        c1 = (c1 << 5) | (c1 >> 27);

        c3 += c2;
        c2 = (c2 << 9) | (c2 >> 23);

        c4 += c3;
        c3 = (c3 << 14) | (c3 >> 18);

        c5 += c4;
        c4 = (c4 << 20) | (c4 >> 12);

        c6 += c5;
        c5 = (c5 << 27) | (c5 >> 5);

        c7 += c6;
        c6 = (c6 << 32) | (c6 >> 0);

        h1 = g;
        g = f;
        f = e;
        e = d + c6;
        d = c;
        c = b;
        b = a;
        a = c0 + c7;
    }

    h[0] += a;
    h[1] += b;
    h[2] += c;
    h[3] += d;
    h[4] += e;
    h[5] += f;
    h[6] += g;
    h[7] += h1;
}

int main(int argc, char **argv) {
    sha256_ctx ctx;
    uint8_t digest[DIGEST_SIZE];
    int i;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s string\n", argv[0]);
        return EXIT_FAILURE;
    }

    sha256_init(&ctx);
    sha256_update(&ctx, (uint8_t *)argv[1], strlen(argv[1]));
    sha256_final(&ctx, digest);

    for (i = 0; i < DIGEST_SIZE; i++) {
        printf("%02x", digest[i]);
    }
    printf("\n");

    return EXIT_SUCCESS;
}