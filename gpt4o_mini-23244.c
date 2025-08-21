//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

// Function prototypes
unsigned long calculate_checksum(const char *data, size_t length);
void display_usage(const char *prog_name);

int main(int argc, char *argv[]) {
    FILE *file;
    char buffer[BUFFER_SIZE];
    unsigned long checksum = 0;
    size_t bytesRead = 0;
    
    // Check for command-line arguments
    if (argc != 2) {
        display_usage(argv[0]);
        return EXIT_FAILURE;
    }

    // Open the file specified in the command line
    file = fopen(argv[1], "rb");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read the file in chunks and calculate the checksum
    while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
        checksum += calculate_checksum(buffer, bytesRead);
    }

    if (ferror(file)) {
        perror("Error reading file");
        fclose(file);
        return EXIT_FAILURE;
    }

    fclose(file);
    
    // Output the result
    printf("Checksum for file '%s': %lu\n", argv[1], checksum);
    return EXIT_SUCCESS;
}

// Function to calculate a simple checksum
unsigned long calculate_checksum(const char *data, size_t length) {
    unsigned long sum = 0;
    for (size_t i = 0; i < length; i++) {
        sum += (unsigned char)data[i];
    }
    return sum;
}

// Function to display usage information
void display_usage(const char *prog_name) {
    fprintf(stderr, "Usage: %s <filename>\n", prog_name);
    fprintf(stderr, "Calculates the checksum of the specified file.\n");
}