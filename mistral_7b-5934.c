//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: futuristic
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define BLOCK_SIZE 128
#define CHECKSUM_SIZE 4

typedef struct {
    uint8_t data[BLOCK_SIZE];
    uint32_t checksum;
} Block;

void calculate_checksum(uint8_t* buffer, size_t size) {
    uint32_t checksum = 0;
    for (size_t i = 0; i < size; ++i) {
        checksum = ((checksum << 8) | checksum) ^ buffer[i];
    }
    // Swap bytes for little-endian architecture
    checksum = ((checksum << 24) & 0xFF000000) |
              ((checksum << 8) & 0x00FF0000) |
              ((checksum << 16) & 0x0000FF00) |
              (checksum >> 24);
}

void process_data(const char* input_file, char* output_file) {
    FILE* input = fopen(input_file, "rb");
    if (input == NULL) {
        perror("Error opening input file");
        return;
    }

    FILE* output = fopen(output_file, "wb");
    if (output == NULL) {
        perror("Error opening output file");
        fclose(input);
        return;
    }

    Block block;
    size_t bytes_read = 0;
    while ((bytes_read = fread(block.data, 1, BLOCK_SIZE, input)) > 0) {
        calculate_checksum(block.data, bytes_read);
        fwrite(block.data, 1, BLOCK_SIZE, output);
        fwrite(&block.checksum, CHECKSUM_SIZE, 1, output);
    }

    fclose(input);
    fclose(output);
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    process_data(argv[1], argv[2]);

    printf("Checksum calculation completed successfully.\n");
    return 0;
}