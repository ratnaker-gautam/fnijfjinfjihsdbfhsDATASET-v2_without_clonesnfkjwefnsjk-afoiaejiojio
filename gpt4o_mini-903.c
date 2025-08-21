//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

// Function to calculate the checksum of a byte array
uint32_t calculate_checksum(const uint8_t *data, size_t length) {
    uint32_t checksum = 0;

    for (size_t i = 0; i < length; i++) {
        checksum += data[i];
    }

    return checksum;
}

// Function to read a file and return its contents in a byte array
uint8_t* read_file(const char *filename, size_t *length) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        return NULL;
    }

    // Seek to the end of the file to determine the size
    fseek(file, 0, SEEK_END);
    *length = ftell(file);
    rewind(file);

    // Allocate memory for the file contents
    uint8_t *buffer = malloc(*length);
    if (!buffer) {
        perror("Memory allocation failed");
        fclose(file);
        return NULL;
    }

    // Read the file into the buffer
    fread(buffer, 1, *length, file);
    fclose(file);

    return buffer;
}

// Function to print the checksum in a formatted manner
void print_checksum(uint32_t checksum) {
    printf("Checksum: 0x%08X\n", checksum);
}

// Main function to drive the program
int main(int argc, char *argv[]) {
    // Check for correct number of arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    size_t length;
    uint8_t *data = read_file(argv[1], &length);
    if (!data) {
        return EXIT_FAILURE;
    }

    // Calculate the checksum of the read file data
    uint32_t checksum = calculate_checksum(data, length);

    // Print the calculated checksum
    print_checksum(checksum);

    // Free the allocated memory
    free(data);

    return EXIT_SUCCESS;
}