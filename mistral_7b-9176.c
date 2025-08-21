//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: active
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#define MAX_BLOCK_SIZE 1024
#define CHECKSUM_SIZE 4

typedef struct {
    uint8_t buffer[MAX_BLOCK_SIZE];
    uint32_t checksum;
} Block;

void calculate_checksum(Block *block) {
    uint32_t current_checksum = 0;

    for (int i = 0; i < MAX_BLOCK_SIZE; i++) {
        current_checksum = (current_checksum >> 8) + current_checksum & 0xFFFFFFFF;
        current_checksum ^= block->buffer[i];
    }

    block->checksum = current_checksum;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    Block current_block;
    bool first_block = true;
    uint32_t total_checksum = 0;

    while (!feof(file)) {
        size_t bytes_read = fread(current_block.buffer, sizeof(current_block.buffer), 1, file);

        if (bytes_read > 0) {
            if (first_block) {
                first_block = false;
                calculate_checksum(&current_block);
                printf("Block 0 checksum: %08x\n", current_block.checksum);
            }

            calculate_checksum(&current_block);
            total_checksum += current_block.checksum;
        }
    }

    fclose(file);
    printf("Total checksum: %08x\n", total_checksum);

    return 0;
}