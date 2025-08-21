//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define CHUNK_SIZE 1024

typedef struct checksum_ctx {
    uint32_t sum;
} checksum_ctx_t;

void checksum_init(checksum_ctx_t *ctx)
{
    ctx->sum = 0;
}

void checksum_update(checksum_ctx_t *ctx, const void *data, size_t len)
{
    const uint8_t *bytes = data;
    while (len--) {
        ctx->sum += *bytes++;
    }
}

uint32_t checksum_finalize(checksum_ctx_t *ctx)
{
    return ctx->sum;
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (!fp) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    checksum_ctx_t ctx;
    checksum_init(&ctx);

    uint8_t buf[CHUNK_SIZE];
    size_t len;
    while ((len = fread(buf, 1, CHUNK_SIZE, fp)) > 0) {
        checksum_update(&ctx, buf, len);
    }

    if (ferror(fp)) {
        perror("fread");
        fclose(fp);
        return EXIT_FAILURE;
    }

    fclose(fp);

    uint32_t checksum = checksum_finalize(&ctx);

    printf("Checksum: %08x\n", checksum);

    return EXIT_SUCCESS;
}