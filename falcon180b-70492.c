//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define FILE_HEADER_SIZE 1024
#define BLOCK_SIZE 4096

typedef struct {
    char magic[8];
    uint32_t version;
    uint32_t num_blocks;
    uint32_t block_size;
} FileHeader;

typedef struct {
    uint32_t block_num;
    uint32_t next_block_num;
    uint8_t data[BLOCK_SIZE - 2 * sizeof(uint32_t)];
} Block;

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        printf("Error opening file.\n");
        return 1;
    }

    FileHeader header;
    fread(&header, sizeof(header), 1, file);

    if (strcmp(header.magic, "FILE_MAGIC")!= 0 || header.version!= 1) {
        printf("Invalid file format.\n");
        fclose(file);
        return 1;
    }

    Block *blocks = malloc(header.num_blocks * sizeof(Block));
    if (!blocks) {
        printf("Out of memory.\n");
        fclose(file);
        return 1;
    }

    fseek(file, FILE_HEADER_SIZE, SEEK_SET);

    uint32_t curr_block_num = 0;
    while (curr_block_num < header.num_blocks) {
        Block *block = &blocks[curr_block_num];

        fread(block, sizeof(Block), 1, file);

        if (block->block_num!= curr_block_num) {
            printf("Block numbers do not match.\n");
            free(blocks);
            fclose(file);
            return 1;
        }

        curr_block_num++;
    }

    fclose(file);

    printf("Data recovery successful!\n");

    return 0;
}