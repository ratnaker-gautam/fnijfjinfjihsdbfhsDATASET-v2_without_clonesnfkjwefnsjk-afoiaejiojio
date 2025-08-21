//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 512

void print_block(char *block) {
    int i;
    for (i = 0; i < BLOCK_SIZE; i++) {
        printf("%02X ", block[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "wb");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(input_file);
        return 1;
    }

    char block[BLOCK_SIZE];
    int bytes_read;
    while ((bytes_read = fread(block, 1, BLOCK_SIZE, input_file)) > 0) {
        if (bytes_read!= BLOCK_SIZE) {
            printf("Warning: Input file is not a multiple of block size.\n");
        }
        int i;
        for (i = 0; i < bytes_read; i++) {
            if (block[i] == 0) {
                printf("Warning: Input file contains null bytes.\n");
                break;
            }
        }
        if (i == bytes_read) {
            fwrite(block, 1, bytes_read, output_file);
        }
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}