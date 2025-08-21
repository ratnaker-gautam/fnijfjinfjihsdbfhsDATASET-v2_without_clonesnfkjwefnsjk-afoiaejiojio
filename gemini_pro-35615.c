//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define CHUNK_SIZE 1024

// Calculate the checksum of a file
uint32_t calculate_checksum(const char *filename) {
    // Open the file
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("fopen");
        return 0;
    }

    // Read the file in chunks
    uint32_t checksum = 0;
    uint8_t buffer[CHUNK_SIZE];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, CHUNK_SIZE, file)) > 0) {
        // Update the checksum
        for (size_t i = 0; i < bytes_read; i++) {
            checksum += buffer[i];
        }
    }

    // Close the file
    fclose(file);

    // Return the checksum
    return checksum;
}

// Print the usage information
void print_usage() {
    printf("Usage: checksum <filename>\n");
    printf("Calculates the checksum of a file.\n");
}

// Main function
int main(int argc, char **argv) {
    // Check the number of arguments
    if (argc != 2) {
        print_usage();
        return EXIT_FAILURE;
    }

    // Calculate the checksum of the file
    uint32_t checksum = calculate_checksum(argv[1]);

    // Print the checksum
    printf("Checksum: %u\n", checksum);

    // Return success
    return EXIT_SUCCESS;
}