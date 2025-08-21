//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Function to calculate the checksum of the given data
uint32_t calculate_checksum(const uint8_t *data, size_t length) {
    uint32_t checksum = 0;
    for (size_t i = 0; i < length; i++) {
        checksum += data[i];  // Simple additive checksum
        checksum = (checksum & 0xFFFFFFFF); // Keep it 32-bits
    }
    return checksum;
}

// Function to print the checksum in a human-readable format
void print_checksum(uint32_t checksum) {
    printf("Checksum: 0x%08X\n", checksum);
}

// Function to read a file and return its content as a byte array
uint8_t *read_file(const char *filename, size_t *out_length) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file");
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    uint8_t *buffer = malloc(file_size);
    if (!buffer) {
        perror("Failed to allocate memory");
        fclose(file);
        return NULL;
    }

    size_t read_bytes = fread(buffer, 1, file_size, file);
    if (read_bytes != file_size) {
        perror("Failed to read the entire file");
        free(buffer);
        fclose(file);
        return NULL;
    }

    fclose(file);
    *out_length = file_size;
    return buffer;
}

// Function to display usage information
void display_usage() {
    printf("Usage: checksum_calculator <filename>\n");
}

// Main function
int main(int argc, char *argv[]) {
    // Check the number of command-line arguments
    if (argc != 2) {
        display_usage();
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    size_t file_length;
    
    // Read the file and get its content
    uint8_t *file_content = read_file(filename, &file_length);
    if (!file_content) {
        return EXIT_FAILURE;
    }

    // Calculate checksum
    uint32_t checksum = calculate_checksum(file_content, file_length);
    
    // Print out the resulting checksum
    print_checksum(checksum);
    
    // Free allocated memory
    free(file_content);
    return EXIT_SUCCESS;
}