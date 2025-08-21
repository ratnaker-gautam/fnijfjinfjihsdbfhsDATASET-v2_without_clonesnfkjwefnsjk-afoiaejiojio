//MISTRAL-7B DATASET v1.0 Category: Data recovery tool ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define HEADER_SIZE 10
#define DATA_BLOCK_SIZE 512
#define MAX_BLOCKS 1024

typedef struct {
    uint32_t magic;
    uint32_t version;
    uint32_t num_blocks;
} RecoverMeHeader;

typedef struct {
    uint8_t data[DATA_BLOCK_SIZE];
} DataBlock;

DataBlock blocks[MAX_BLOCKS];
RecoverMeHeader header;
FILE *input_file;

void read_header() {
    fread(&header, sizeof(header), 1, input_file);
}

void read_data_block(uint32_t block_num) {
    fseek(input_file, block_num * DATA_BLOCK_SIZE, SEEK_SET);
    fread(&blocks[block_num], sizeof(DataBlock), 1, input_file);
}

void print_recovered_data() {
    printf("Recovered data:\n");
    for (int i = 0; i < header.num_blocks && i < MAX_BLOCKS; ++i) {
        if (i % 10 == 0) {
            printf("\nBlock %d:\n", i);
        }
        printf("%.*s", DATA_BLOCK_SIZE, (char*)blocks[i].data);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "rb");
    if (!input_file) {
        perror("Error opening file");
        return 1;
    }

    read_header();

    if (header.magic != 0xDEADBEEF || header.version != 1) {
        fprintf(stderr, "Invalid RecoverMe file\n");
        fclose(input_file);
        return 1;
    }

    for (int i = 0; i < header.num_blocks && i < MAX_BLOCKS; ++i) {
        read_data_block(i);
    }

    print_recovered_data();

    fclose(input_file);
    return 0;
}