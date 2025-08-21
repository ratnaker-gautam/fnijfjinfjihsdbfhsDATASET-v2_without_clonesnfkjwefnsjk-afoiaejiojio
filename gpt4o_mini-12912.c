//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define BUFFER_SIZE 1024

// Function to calculate the checksum of a given file
uint32_t calculate_checksum(FILE *file) {
    uint32_t checksum = 0;
    uint8_t buffer[BUFFER_SIZE];
    
    // Read the file in chunks and update the checksum
    size_t bytesRead;
    while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
        for (size_t i = 0; i < bytesRead; i++) {
            checksum += buffer[i];
        }
    }
    
    return checksum;
}

// Function to open a file and calculate its checksum
void check_file(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Could not open file");
        return;
    }

    uint32_t checksum = calculate_checksum(file);
    printf("Checksum of '%s': %u\n", filename, checksum);

    fclose(file);
}

// Function to display usage information
void display_usage(const char *program_name) {
    printf("Usage: %s <file1> <file2> ... <fileN>\n", program_name);
    printf("Calculates the checksum of each specified file.\n");
}

// Main function to handle command line arguments and initiate checksum calculation
int main(int argc, char **argv) {
    if (argc < 2) {
        display_usage(argv[0]);
        return EXIT_FAILURE;
    }

    for (int i = 1; i < argc; i++) {
        check_file(argv[i]);
    }

    return EXIT_SUCCESS;
}