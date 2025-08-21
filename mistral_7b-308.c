//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// Ada Lovelace inspired C checksum calculator

#define BLOCK_SIZE 256
#define CHECKSUM_SIZE 4

typedef struct {
    uint8_t buffer[BLOCK_SIZE];
    uint32_t checksum;
} checksum_context_t;

void checksum_update(checksum_context_t *context, const uint8_t *data, size_t length) {
    size_t i;
    for (i = 0; i < length; i++) {
        context->checksum += context->buffer[i] ^ data[i];
        context->buffer[i % BLOCK_SIZE] = data[i];
    }
}

void checksum_finalize(checksum_context_t *context, uint8_t *checksum_out) {
    size_t i;
    for (i = context->checksum & (BLOCK_SIZE - 1); i < BLOCK_SIZE; i++) {
        context->checksum += context->buffer[i];
        context->buffer[i] = ~context->buffer[i];
    }

    checksum_out[0] = (context->checksum >> 24) & 0xFF;
    checksum_out[1] = (context->checksum >> 16) & 0xFF;
    checksum_out[2] = (context->checksum >> 8) & 0xFF;
    checksum_out[3] = context->checksum & 0xFF;
}

int main() {
    const char *input_data = "Ada Lovelace, the world's first computer programmer, was born on December 10, 1815.";
    size_t input_length = strlen(input_data);

    checksum_context_t context;
    memset(&context, 0, sizeof(context));

    checksum_update(&context, (const uint8_t *)input_data, input_length);

    uint8_t checksum[CHECKSUM_SIZE];
    checksum_finalize(&context, checksum);

    printf("Input data: %s\n", input_data);
    printf("Checksum: ");
    for (size_t i = 0; i < CHECKSUM_SIZE; i++) {
        printf(" %02X", checksum[i]);
    }
    printf("\n");

    return 0;
}