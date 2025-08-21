//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Calculate the checksum of a buffer
uint16_t calculate_checksum(const void *buffer, size_t size) {
    uint16_t checksum = 0;
    const uint8_t *bytes = (const uint8_t *) buffer;

    for (size_t i = 0; i < size; i++) {
        checksum += bytes[i];
    }

    return checksum;
}

// Print the checksum of a buffer in hexadecimal format
void print_checksum(const void *buffer, size_t size) {
    uint16_t checksum = calculate_checksum(buffer, size);

    printf("Checksum: 0x%04X\n", checksum);
}

int main(int argc, char **argv) {
    // Check if the user specified a file name
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file name>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the file
    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Get the size of the file
    fseek(file, 0, SEEK_END);
    size_t size = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Allocate a buffer to hold the file contents
    void *buffer = malloc(size);
    if (buffer == NULL) {
        perror("Error allocating buffer");
        fclose(file);
        return EXIT_FAILURE;
    }

    // Read the file into the buffer
    if (fread(buffer, size, 1, file) != 1) {
        perror("Error reading file");
        fclose(file);
        free(buffer);
        return EXIT_FAILURE;
    }

    // Close the file
    fclose(file);

    // Calculate and print the checksum of the buffer
    print_checksum(buffer, size);

    // Free the buffer
    free(buffer);

    return EXIT_SUCCESS;
}