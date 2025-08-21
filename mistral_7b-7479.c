//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define CHECKSUM_SIZE 4

typedef struct checksum_ctx {
    uint32_t total;
    uint32_t buffer[CHECKSUM_SIZE];
} checksum_ctx;

static void checksum_update(checksum_ctx *ctx, const void *data, size_t len) {
    const uint8_t *ptr = data;
    while (len--) {
        ctx->buffer[0] += *ptr++;
        ctx->buffer[1] += ctx->buffer[0];
    }
    ctx->total += ctx->buffer[1];
}

void checksum_finalize(checksum_ctx *ctx, uint8_t *out) {
    ctx->buffer[0] ^= ctx->buffer[1];
    ctx->buffer[1] = ctx->total;
    ctx->total = 0;

    memcpy(out, ctx->buffer, CHECKSUM_SIZE);
}

void print_checksum(const uint8_t *data, size_t len) {
    checksum_ctx ctx = { 0 };
    uint8_t out[CHECKSUM_SIZE] = { 0 };

    checksum_update(&ctx, data, len);
    checksum_finalize(&ctx, out);

    for (size_t i = 0; i < CHECKSUM_SIZE; i++)
        printf("%.2X", out[i]);

    putchar('\n');
}

int main() {
    char *str = "This is a C checksum calculator program.\n";
    size_t len = strlen(str);

    printf("Input string:\n");
    puts(str);
    printf("Checksum: ");
    print_checksum(str, len);

    return EXIT_SUCCESS;
}