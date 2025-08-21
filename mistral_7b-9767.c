//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: optimized
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define BLOCK_SIZE 1024

typedef struct {
    uint32_t sum;
    uint32_t buffer[3];
} checksum_context_t;

void checksum_update(checksum_context_t* ctx, const void* data, size_t size) {
    const uint8_t* ptr = data;
    while (size--) {
        ctx->buffer[2] ^= *ptr++;
        uint32_t t = ctx->buffer[0] += ctx->buffer[1];
        ctx->buffer[1] = ctx->buffer[2];
        ctx->buffer[2] = t;
    }
}

void checksum_final(checksum_context_t* ctx, uint8_t* out) {
    uint32_t t = ctx->buffer[0];
    ctx->buffer[0] += ctx->buffer[1];
    ctx->buffer[1] = t;

    t = ctx->buffer[1] += ctx->buffer[2];
    ctx->buffer[2] = t;

    t = ctx->buffer[0] += ctx->sum;
    ctx->sum = ctx->buffer[1] = ctx->buffer[2] = t;

    *((uint32_t*) out) = ctx->sum;
}

int main(void) {
    checksum_context_t ctx = { 0xdeadbeef, 0xdeadbeef, 0xdeadbeef };

    FILE* fp = fopen("input.bin", "rb");
    if (!fp) {
        perror("Error opening file");
        return 1;
    }

    size_t bytes_read;
    char buffer[BLOCK_SIZE];
    while ((bytes_read = fread(buffer, sizeof(char), BLOCK_SIZE, fp)) > 0) {
        checksum_update(&ctx, buffer, bytes_read);
    }

    fclose(fp);

    uint8_t out[4];
    checksum_final(&ctx, out);

    printf("Checksum: ");
    for (size_t i = 0; i < sizeof(out); ++i) {
        printf("%02x", out[i]);
    }
    printf("\n");

    return 0;
}