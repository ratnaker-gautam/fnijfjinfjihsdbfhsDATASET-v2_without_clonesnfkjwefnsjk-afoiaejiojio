//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define BLOCK_SIZE 1024
#define CHECKSUM_SIZE 4

typedef struct {
    uint8_t data[BLOCK_SIZE];
    uint32_t checksum;
} block_t;

void calculate_checksum(uint8_t *data, uint32_t length) {
    uint32_t checksum = 0xFFFFFFFF;

    for (uint32_t i = 0; i < length; i++) {
        checksum = (checksum << 1) ^ data[i];
    }

    checksum = ~checksum;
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

    block_t block;
    uint32_t checksum = 0;

    while (fread(block.data, sizeof(block.data), 1, file)) {
        calculate_checksum(block.data, sizeof(block.data));
        checksum += block.checksum;
    }

    fclose(file);

    uint8_t checksum_bytes[CHECKSUM_SIZE];
    memcpy(checksum_bytes, &checksum, CHECKSUM_SIZE);

    printf("File checksum:\n");
    for (uint32_t i = 0; i < CHECKSUM_SIZE; i++) {
        printf("%.2X", checksum_bytes[i]);
    }
    printf("\n");

    return 0;
}