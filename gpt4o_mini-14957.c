//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

// Function Declarations
unsigned long calculate_checksum(const char *data);
void display_result(const char *filename, unsigned long checksum);

int main(int argc, char *argv[]) {
    // Check for correct number of command line arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Unable to open file");
        return EXIT_FAILURE;
    }

    char buffer[BUFFER_SIZE];
    unsigned long total_checksum = 0;
    size_t bytes_read;

    // Read the file and continuously calculate checksum
    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
        total_checksum += calculate_checksum(buffer);
    }
    
    // Handle case when fread fails
    if (ferror(file)) {
        perror("Error reading file");
        fclose(file);
        return EXIT_FAILURE;
    }

    // Close the file
    fclose(file);
    
    // Display the checksum result
    display_result(filename, total_checksum);
    
    return EXIT_SUCCESS;
}

// Function to calculate checksum of a data buffer
unsigned long calculate_checksum(const char *data) {
    unsigned long checksum = 0;
    for (size_t i = 0; i < strlen(data); i++) {
        checksum += (unsigned char)data[i]; // Summing ASCII values
    }
    return checksum;
}

// Function to display the final checksum result
void display_result(const char *filename, unsigned long checksum) {
    printf("Checksum for file '%s': %lu\n", filename, checksum);
}