//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: safe
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 1024

// Function to calculate checksum of a file
unsigned long calculate_checksum(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Error opening file");
        return 0;
    }

    unsigned long checksum = 0;
    char buffer[BUFFER_SIZE];
    size_t bytesRead;

    // Read the file in chunks and compute the checksum
    while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
        for (size_t i = 0; i < bytesRead; i++) {
            checksum += (unsigned char)buffer[i]; // Add byte to checksum
        }
    }

    // Handle potential read error
    if (ferror(file)) {
        perror("Error reading file");
        fclose(file);
        return 0;
    }

    fclose(file);
    return checksum;
}

// Function to display the checksum in hexadecimal format
void display_checksum(const char *filename, unsigned long checksum) {
    printf("Checksum for file '%s': %08lx\n", filename, checksum);
}

int main(int argc, char *argv[]) {
    // Check if the filename is provided
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    unsigned long checksum = calculate_checksum(filename);

    // Exit if checksum calculation failed
    if (checksum == 0) {
        return EXIT_FAILURE;
    }

    display_checksum(filename, checksum);
    
    return EXIT_SUCCESS;
}