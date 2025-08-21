//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>

#define BLOCK_SIZE 512
#define MAGIC_NUMBER 0x12345678

typedef struct {
    uint32_t magic_number;
    uint32_t version;
    uint32_t block_count;
    uint32_t data_start_block;
} superblock_t;

typedef struct {
    uint32_t block_number;
    uint32_t data_length;
    uint8_t data[];
} data_block_t;

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <image file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *image_file = argv[1];

    int fd = open(image_file, O_RDONLY);
    if (fd < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    superblock_t superblock;
    if (read(fd, &superblock, sizeof(superblock)) != sizeof(superblock)) {
        perror("read superblock");
        return EXIT_FAILURE;
    }

    if (superblock.magic_number != MAGIC_NUMBER) {
        fprintf(stderr, "Invalid magic number: %08x\n", superblock.magic_number);
        return EXIT_FAILURE;
    }

    if (superblock.version != 1) {
        fprintf(stderr, "Invalid version: %u\n", superblock.version);
        return EXIT_FAILURE;
    }

    data_block_t data_block;
    for (uint32_t i = 0; i < superblock.block_count; i++) {
        if (lseek(fd, superblock.data_start_block * BLOCK_SIZE + i * BLOCK_SIZE, SEEK_SET) < 0) {
            perror("lseek");
            return EXIT_FAILURE;
        }

        if (read(fd, &data_block, sizeof(data_block)) != sizeof(data_block)) {
            perror("read data block");
            return EXIT_FAILURE;
        }

        if (data_block.block_number != i) {
            fprintf(stderr, "Invalid block number: %u\n", data_block.block_number);
            return EXIT_FAILURE;
        }

        if (data_block.data_length <= 0 || data_block.data_length > BLOCK_SIZE - sizeof(data_block_t)) {
            fprintf(stderr, "Invalid data length: %u\n", data_block.data_length);
            return EXIT_FAILURE;
        }

        printf("Found data block %u with %u bytes of data:\n", data_block.block_number, data_block.data_length);
        fwrite(data_block.data, data_block.data_length, 1, stdout);
        printf("\n");
    }

    close(fd);

    return EXIT_SUCCESS;
}