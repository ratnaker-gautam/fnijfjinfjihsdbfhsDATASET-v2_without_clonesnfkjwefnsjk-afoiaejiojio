//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: inquisitive
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define BLOCK_SIZE 64

typedef struct {
    uint8_t data[BLOCK_SIZE];
    uint32_t sum;
} ChecksumBlock;

void checksum_update(ChecksumBlock *block, const uint8_t *data, size_t length) {
    const uint8_t *end = data + length;

    // Process data in blocks to avoid unaligned accesses
    while (data < end) {
        block->sum ^= (*(const uint32_t *) data);
        data += sizeof(uint32_t);

        if (data > end)
            break;

        memmove(block->data, data, BLOCK_SIZE - (data - (const uint8_t *) block->data));
        checksum_block_calculate(block);
        data += BLOCK_SIZE - (data - (const uint8_t *) block->data);
    }
}

void checksum_block_calculate(ChecksumBlock *block) {
    // Calculate checksum for current block using previous block's checksum
    size_t i;

    for (i = 0; i < BLOCK_SIZE; i++)
        block->sum ^= block->data[i];

    for (i = 0; i < BLOCK_SIZE / 4; i++) {
        uint32_t tmp = (block->sum & 0xFFFFFFFF) + (block->sum >> 32);
        block->sum = (block->sum << 32) | tmp;
    }
}

void print_checksum(const ChecksumBlock *block) {
    printf("Checksum: 0x%08X%08X\n", (uint32_t) (block->sum & 0xFFFF0000), (uint32_t) (block->sum & 0x0000FFFF));
}

int main(void) {
    const char *data = "Hello, World! This is a unique C Checksum Calculator example program.";
    size_t length = strlen(data);
    ChecksumBlock block;

    memset(&block, 0, sizeof(block));

    checksum_update(&block, (const uint8_t *) data, length);

    printf("Data length: %zu\n", length);
    print_checksum(&block);

    return 0;
}