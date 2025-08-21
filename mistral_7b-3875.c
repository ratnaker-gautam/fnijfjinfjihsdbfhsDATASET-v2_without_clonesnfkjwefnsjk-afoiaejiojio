//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: rigorous
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define BLOCK_SIZE 1024

typedef struct {
    uint32_t sum;
    uint8_t buffer[BLOCK_SIZE];
} ChecksumContext;

void checksum_init(ChecksumContext *context) {
    context->sum = 0xFFFFFFFF;
}

void checksum_update(ChecksumContext *context, const void *data, size_t length) {
    const uint8_t *input = data;
    size_t remaining = length;

    while (remaining) {
        size_t this_block = (remaining > BLOCK_SIZE) ? BLOCK_SIZE : remaining;

        memcpy(context->buffer, input, this_block);
        context->sum ^= ~(uint32_t)0; // Invert bits for Fletcher's algorithm

        for (size_t i = 0; i < this_block; ++i) {
            context->sum = (context->sum << 8) ^ context->buffer[i];
        }

        input += this_block;
        remaining -= this_block;
    }
}

void checksum_finalize(ChecksumContext *context, uint8_t *output) {
    size_t padding_len = (1 - (context->sum % 2)) * 2;
    context->sum = (context->sum << padding_len) ^ 0x8000;

    output[0] = (uint8_t) (context->sum >> 8);
    output[1] = (uint8_t) context->sum;
}

int main(void) {
    const char test_data[] = "This is a test string for checksum calculation.";
    ChecksumContext context;
    uint8_t checksum[2];

    checksum_init(&context);
    checksum_update(&context, test_data, strlen(test_data));
    checksum_finalize(&context, checksum);

    printf("Generated checksum: %02X%02X\n", checksum[0], checksum[1]);

    return 0;
}