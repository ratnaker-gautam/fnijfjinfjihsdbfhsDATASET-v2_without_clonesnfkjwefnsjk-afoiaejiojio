//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define MAX_BUFFER_SIZE 1024

// Function to compute the checksum of a file
uint32_t calculate_checksum(FILE *file) {
    uint32_t checksum = 0;
    unsigned char buffer[MAX_BUFFER_SIZE];
    size_t bytesRead;

    // Read the file in chunks
    while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        for (size_t i = 0; i < bytesRead; i++) {
            checksum += buffer[i]; // Add each byte to the checksum
        }
    }
    
    // Handle any reading errors
    if (ferror(file)) {
        perror("Error reading the file");
        return 0; // Return 0 as an error signal
    }

    return checksum; // Return the computed checksum
}

int main(int argc, char *argv[]) {
    // Check for the correct number of command line arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the file provided by the user
    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Calculate checksum
    uint32_t checksum = calculate_checksum(file);
    
    // Check if checksum calculation had an error
    if (checksum == 0 && ferror(file)) {
        fclose(file);
        return EXIT_FAILURE; // Exit if there was an error
    }

    // Close the file
    fclose(file);

    // Print the result
    printf("Checksum of file '%s': %u\n", argv[1], checksum);
    
    return EXIT_SUCCESS; // Successful execution
}