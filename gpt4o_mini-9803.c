//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

// Function to calculate checksum
unsigned long calculate_checksum(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Oops! Could not open file %s. Please check the filename and try again.\n", filename);
        return -1;
    }

    unsigned long checksum = 0;
    unsigned char buffer[1024]; // Buffer to hold data chunks
    size_t bytesRead;

    // Read the file in chunks
    while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        for (size_t i = 0; i < bytesRead; i++) {
            checksum += buffer[i]; // Adding the byte values to the checksum
        }
    }

    fclose(file);
    return checksum;
}

// Main function
int main(int argc, char *argv[]) {
    // Check user input
    if (argc < 2) {
        printf("Hello, delightful developer! 🎉 To use this program, please provide the filename as an argument.\n");
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Get the filename from arguments
    const char *filename = argv[1];

    printf("Calculating checksum for the file: %s...\n", filename);
    
    // Calculate checksum
    unsigned long checksum = calculate_checksum(filename);
    
    // Check for errors
    if (checksum == (unsigned long)-1) {
        return 1; // Error occurred while reading the file
    }

    // Output the result
    printf("The delightful checksum for the file '%s' is: %lu\n", filename, checksum);
    printf("Isn't programming fun? Keep coding and make magic happen! ✨\n");

    return 0; // Success!
}