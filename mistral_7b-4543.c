//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: immersive
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define CHECKSUM_SIZE 4

typedef struct checksum_ctx_t {
    uint32_t sum;
    uint32_t len;
} checksum_ctx_t;

void checksum_update(checksum_ctx_t *ctx, const void *data, size_t len) {
    const uint8_t *buf = data;
    while (len--) {
        ctx->sum += *buf++;
        ctx->len++;
    }
}

uint32_t checksum_finish(checksum_ctx_t *ctx) {
    uint32_t result = ctx->sum;
    memset(ctx, 0, sizeof(checksum_ctx_t));

    // Swallow trailing bytes, if any
    if (ctx->len % 4) {
        uint8_t padding[4 - (ctx->len % 4)];
        checksum_update(ctx, padding, 4 - (ctx->len % 4));
    }

    // Calculate final checksum word
    result = (result << 16) ^ (result >> 16);
    result = (result & 0xFFFF) << 16 | (result >> 16 & 0xFFFF);

    return result;
}

void print_checksum(const uint8_t *data, size_t len) {
    checksum_ctx_t ctx;
    checksum_update(&ctx, data, len);
    printf("Checksum: ");
    uint32_t sum = checksum_finish(&ctx);
    for (int i = 0; i < CHECKSUM_SIZE; i++) {
        printf("%02X", (sum >> (8 * (CHECKSUM_SIZE - i - 1))) & 0xFF);
    }
    printf("\n");
}

int main(void) {
    const uint8_t test_data[] = {
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
        0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF
    };

    printf("Test data:\n");
    for (size_t i = 0; i < sizeof(test_data); i++) {
        printf("%02X ", test_data[i]);
    }
    printf("\n");

    print_checksum(test_data, sizeof(test_data));

    return 0;
}