//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define BUFFER_SIZE 1024

// Function to calculate the checksum using a simple algorithm (sum of bytes)
uint32_t calculate_checksum(const char *data, size_t length) {
    uint32_t checksum = 0;
    for (size_t i = 0; i < length; i++) {
        checksum += (uint8_t)data[i];
    }
    return checksum;
}

// Function to read the input file and return its contents
char *read_file(const char *filename, size_t *out_length) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    char *buffer = malloc(file_size);
    if (!buffer) {
        perror("Error allocating memory");
        fclose(file);
        return NULL;
    }

    fread(buffer, 1, file_size, file);
    fclose(file);
    *out_length = (size_t)file_size;
    return buffer;
}

// Function to write the checksum to a file
void write_checksum_to_file(const char *filename, uint32_t checksum) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Error opening output file");
        return;
    }
    fprintf(file, "Checksum: %u\n", checksum);
    fclose(file);
}

// Function to display help information
void display_help() {
    printf("Checksum Calculator\n");
    printf("Usage: checksum_calculator <input_file> <output_file>\n");
    printf("Calculates the checksum of the input file and writes it to the output file.\n");
}

// Main program
int main(int argc, char *argv[]) {
    if (argc != 3) {
        display_help();
        return EXIT_FAILURE;
    }

    const char *input_file = argv[1];
    const char *output_file = argv[2];

    size_t file_length;
    char *file_data = read_file(input_file, &file_length);
    if (!file_data) {
        return EXIT_FAILURE;
    }

    uint32_t checksum = calculate_checksum(file_data, file_length);
    write_checksum_to_file(output_file, checksum);

    free(file_data);
    printf("Checksum calculated and written to %s\n", output_file);
    return EXIT_SUCCESS;
}