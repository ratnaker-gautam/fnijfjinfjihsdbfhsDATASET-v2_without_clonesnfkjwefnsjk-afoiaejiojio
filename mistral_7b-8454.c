//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define BLOCK_SIZE 1024
#define CHUNK_SIZE 64

typedef struct {
    uint8_t data[CHUNK_SIZE];
    uint32_t checksum;
} chunk_t;

void calculate_checksum(uint8_t *data, size_t size, uint32_t *checksum) {
    *checksum = 0;
    for (size_t i = 0; i < size; i++) {
        *checksum ^= data[i];
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s input_file output_checksum\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        perror("Error opening output file");
        fclose(input_file);
        return EXIT_FAILURE;
    }

    chunk_t chunk;
    size_t bytes_read;
    uint32_t checksum;

    while ((bytes_read = fread(chunk.data, sizeof(uint8_t), CHUNK_SIZE, input_file)) > 0) {
        calculate_checksum(chunk.data, bytes_read, &checksum);
        fwrite(&checksum, sizeof(uint32_t), 1, output_file);
        memset(chunk.data, 0, CHUNK_SIZE);
    }

    if (feof(input_file)) {
        printf("Checksum calculation completed successfully.\n");
    } else {
        perror("Error reading from input file");
        fclose(input_file);
        fclose(output_file);
        return EXIT_FAILURE;
    }

    fclose(input_file);
    fclose(output_file);
    return EXIT_SUCCESS;
}