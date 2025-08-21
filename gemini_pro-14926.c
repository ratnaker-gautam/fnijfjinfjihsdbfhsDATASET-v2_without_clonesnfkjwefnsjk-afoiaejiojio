//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define CHUNK_SIZE 4096

// Calculate the checksum of a file
uint32_t calc_checksum(FILE *file) {
    uint32_t checksum = 0;
    uint8_t chunk[CHUNK_SIZE];
    size_t bytes_read;

    while ((bytes_read = fread(chunk, 1, CHUNK_SIZE, file)) > 0) {
        for (size_t i = 0; i < bytes_read; i++) {
            checksum += chunk[i];
        }
    }

    return checksum;
}

// Print the usage of the program
void print_usage(const char *program_name) {
    printf("Usage: %s <file>\n", program_name);
    printf("Calculates the checksum of a file.\n");
}

int main(int argc, char *argv[]) {
    // Check if the user provided a file name
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    // Open the file
    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Calculate the checksum of the file
    uint32_t checksum = calc_checksum(file);

    // Close the file
    fclose(file);

    // Print the checksum
    printf("Checksum: 0x%08x\n", checksum);

    return EXIT_SUCCESS;
}