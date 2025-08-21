//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: sophisticated
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define BLOCK_SIZE 256
#define CHUNK_SIZE 16

typedef struct checksum_context {
    uint8_t buffer[BLOCK_SIZE];
    size_t pos;
    uint32_t sum;
} checksum_context;

void checksum_update(checksum_context* ctx, const uint8_t* data, size_t len) {
    size_t remaining = BLOCK_SIZE - ctx->pos;

    if (len > remaining) {
        memcpy(ctx->buffer, data, remaining);
        ctx->pos = 0;
        checksum_update(ctx, data + remaining, len - remaining);
        ctx->sum += ctx->pos ? ~(ctx->sum ^ (*(uint32_t*)ctx->buffer)) : 0;
    } else {
        memcpy(ctx->buffer + ctx->pos, data, len);
        ctx->pos += len;
        ctx->sum += ~(ctx->sum ^ ((uint32_t)data[len - 1] << (8 * (3 - (CHUNK_SIZE % 4)))) |
                      *(uint32_t*)(ctx->buffer + ctx->pos - CHUNK_SIZE));
    }
}

void checksum_finalize(checksum_context* ctx, uint8_t* out) {
    size_t remaining = BLOCK_SIZE - ctx->pos;

    if (remaining) {
        memset(ctx->buffer + ctx->pos, 0, remaining);
        checksum_update(ctx, ctx->buffer, remaining);
    }

    *out = (uint8_t)~ctx->sum;
}

int main() {
    char data[] = "This is a sophisticated checksum calculator example.";
    checksum_context ctx = {0};
    uint8_t checksum[sizeof(uint32_t)];

    checksum_update(&ctx, (const uint8_t*)data, strlen(data));
    checksum_finalize(&ctx, checksum);

    printf("Checksum: %08x%08x\n", checksum[0], checksum[1]);

    return 0;
}