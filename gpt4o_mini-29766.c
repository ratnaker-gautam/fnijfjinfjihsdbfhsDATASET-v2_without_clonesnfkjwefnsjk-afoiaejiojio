//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define BLOCK_SIZE 512
#define VALID_BYTE_THRESHOLD 0.9 // 90% of bytes must be valid for a block to be considered valid

void recover_data(const char *input_file, const char *output_file) {
    FILE *input_fp = fopen(input_file, "rb");
    if (!input_fp) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    FILE *output_fp = fopen(output_file, "wb");
    if (!output_fp) {
        perror("Error opening output file");
        fclose(input_fp);
        exit(EXIT_FAILURE);
    }

    unsigned char block[BLOCK_SIZE];
    size_t read_size;
    size_t valid_block_count = 0;
    size_t total_block_count = 0;

    while ((read_size = fread(block, 1, BLOCK_SIZE, input_fp)) > 0) {
        total_block_count++;
        size_t valid_bytes = 0;

        // Check how many valid bytes are in the block
        for (size_t i = 0; i < read_size; i++) {
            if (block[i] >= 32 && block[i] <= 126) { // ASCII printable characters
                valid_bytes++;
            }
        }

        // Calculate the validity of the block
        double validity_ratio = (double)valid_bytes / read_size;
        if (validity_ratio >= VALID_BYTE_THRESHOLD) {
            fwrite(block, 1, read_size, output_fp);
            valid_block_count++;
        }
    }

    fclose(input_fp);
    fclose(output_fp);
    
    printf("Recovered data: %zu out of %zu blocks (%0.2f%% valid).\n",
           valid_block_count, total_block_count, 
           ((double)valid_block_count / total_block_count) * 100.0);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    recover_data(argv[1], argv[2]);

    return EXIT_SUCCESS;
}