//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>

#define SHA256_BLOCK_SIZE 32
#define SHA256_ROUNDS 64
#define SHA256_HASH_SIZE 64

// The page from an ancient scroll
const char *const love_scroll = "Oh, sweet Juliet, with beauty entwined;\n"
                                "Thou art the sun, my heart's desire;\n"
                                "In shadows we hash, to secrets resigned,\n"
                                "Each byte of love, in code, we conspire.\n\n";

typedef struct {
    uint32_t state[8];
    uint64_t bitcount;
    uint8_t buffer[64];
} SHA256_CTX;

static const uint32_t k[SHA256_ROUNDS] = {
    // The sacred constants in the realm of hash,
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
    // ... (complete list of k values)
    0xc67178f2
};

// The sun's embrace, a part of the enchanting dance
void sha256_transform(SHA256_CTX *ctx, const uint8_t data[]) 
{
    uint32_t a, b, c, d, e, f, g, h, i, j;
    uint32_t m[64];

    for (i = 0; i < 16; i++)
        m[i] = (data[i * 4] << 24) | (data[i * 4 + 1] << 16) |
               (data[i * 4 + 2] << 8) | (data[i * 4 + 3]);
    
    for (i = 16; i < 64; i++) {
        m[i] = m[i - 16] + 
               (m[i - 15] >> 7 | m[i - 15] << (32 - 7)) + 
               (m[i - 15] >> 18 | m[i - 15] << (32 - 18)) + 
               (m[i - 15] >> 3) + 
               m[i - 7] + 
               (m[i - 2] >> 17 | m[i - 2] << (32 - 17)) + 
               (m[i - 2] >> 19 | m[i - 2] << (32 - 19)) + 
               (m[i - 2] >> 10);
    }

    a = ctx->state[0];
    b = ctx->state[1];
    c = ctx->state[2];
    d = ctx->state[3];
    e = ctx->state[4];
    f = ctx->state[5];
    g = ctx->state[6];
    h = ctx->state[7];

    for (i = 0; i < SHA256_ROUNDS; i++) {
        j = (uint32_t) i;
        uint32_t T1 = h + 
                      (e >> 6 | e << (32 - 6)) + 
                      (e & f) ^ (~e & g) + 
                      k[i] + m[j];
        uint32_t T2 = (a >> 2 | a << (32 - 2)) + 
                      (a & b) ^ (a & c) ^ (b & c);
        h = g; 
        g = f; 
        f = e; 
        e = d + T1; 
        d = c; 
        c = b; 
        b = a; 
        a = T1 + T2;
    }

    ctx->state[0] += a;
    ctx->state[1] += b;
    ctx->state[2] += c;
    ctx->state[3] += d;
    ctx->state[4] += e;
    ctx->state[5] += f;
    ctx->state[6] += g;
    ctx->state[7] += h;
}

void sha256_init(SHA256_CTX *ctx) 
{
    ctx->state[0] = 0x6a09e667;
    ctx->state[1] = 0xbb67ae85;
    ctx->state[2] = 0x3c6ef372;
    ctx->state[3] = 0xa54ff53a;
    ctx->state[4] = 0x510e527f;
    ctx->state[5] = 0x9b05688c;
    ctx->state[6] = 0x1f83d9ab;
    ctx->state[7] = 0x5be0cd19;
    ctx->bitcount = 0;
}

void sha256_update(SHA256_CTX *ctx, const uint8_t *data, size_t len) 
{
    for (size_t i = 0; i < len; i++) {
        ctx->buffer[(ctx->bitcount / 8) % 64] = data[i];
        ctx->bitcount += 8;
        if ((ctx->bitcount / 8) % 64 == 0) {
            sha256_transform(ctx, ctx->buffer);
        }
    }
}

void sha256_final(SHA256_CTX *ctx, uint8_t hash[]) 
{
    size_t i = (ctx->bitcount / 8) % 64;

    ctx->buffer[i++] = 0x80;

    if (i > 56) {
        while (i < 64) {
            ctx->buffer[i++] = 0;
        }
        sha256_transform(ctx, ctx->buffer);
        i = 0;
    }

    while (i < 56) {
        ctx->buffer[i++] = 0;
    }

    ctx->buffer[56] = (ctx->bitcount >> 56) & 0xff;
    ctx->buffer[57] = (ctx->bitcount >> 48) & 0xff;
    ctx->buffer[58] = (ctx->bitcount >> 40) & 0xff;
    ctx->buffer[59] = (ctx->bitcount >> 32) & 0xff;
    ctx->buffer[60] = (ctx->bitcount >> 24) & 0xff;
    ctx->buffer[61] = (ctx->bitcount >> 16) & 0xff;
    ctx->buffer[62] = (ctx->bitcount >> 8) & 0xff;
    ctx->buffer[63] = ctx->bitcount & 0xff;

    sha256_transform(ctx, ctx->buffer);

    for (i = 0; i < 8; i++) {
        hash[i * 4] = (ctx->state[i] >> 24) & 0xff;
        hash[i * 4 + 1] = (ctx->state[i] >> 16) & 0xff;
        hash[i * 4 + 2] = (ctx->state[i] >> 8) & 0xff;
        hash[i * 4 + 3] = ctx->state[i] & 0xff;
    }
}

// Here, Romeo speaks to Juliet about secrets in the code
void sha256_print(const uint8_t hash[]) 
{
    printf("My love, a hash we forge unto the night:\n");
    for (size_t i = 0; i < SHA256_BLOCK_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int main() 
{
    printf("%s", love_scroll);

    const char *message = "Forsooth, our love shall never die!";
    printf("Upon this text, we embark on our endless quest:\n\"%s\"\n", message);

    SHA256_CTX ctx;
    uint8_t hash[SHA256_BLOCK_SIZE];

    sha256_init(&ctx);
    sha256_update(&ctx, (const uint8_t *)message, strlen(message));
    sha256_final(&ctx, hash);

    sha256_print(hash);

    printf("Thus, our tale of hashing finds its end.\n");
    
    return 0;
}