//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 1024
#define BLOCK_SIZE 128

typedef struct {
    unsigned char buffer[BLOCK_SIZE];
    size_t length;
} checksum_context;

void checksum_update(checksum_context *ctx, const unsigned char *data, size_t length) {
    for (size_t i = 0; i < length; ++i) {
        ctx->buffer[ctx->length++] ^= data[i];
    }
}

unsigned int checksum_finish(checksum_context *ctx) {
    unsigned int sum = 0;
    size_t remaining = ctx->length;

    // Process remaining bytes
    while (remaining > 0) {
        sum ^= ctx->buffer[remaining--];
    }

    return sum;
}

int main(int argc, char **argv) {
    checksum_context ctx = { 0 };

    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (!fp) {
        perror("Error opening file");
        return 1;
    }

    size_t read_bytes;
    char buffer[BLOCK_SIZE];

    while ((read_bytes = fread(buffer, 1, BLOCK_SIZE, fp)) > 0) {
        checksum_update(&ctx, buffer, read_bytes);
    }

    if (feof(fp)) {
        // End of file reached
    } else if (ferror(fp)) {
        perror("Error reading file");
        checksum_context_destroy(&ctx);
        return 1;
    }

    fclose(fp);

    unsigned int checksum = checksum_finish(&ctx);
    printf("Checksum: %x\n", checksum);

    checksum_context_destroy(&ctx);
    return 0;
}

void checksum_context_destroy(checksum_context *ctx) {
    memset(ctx, 0, sizeof(checksum_context));
}