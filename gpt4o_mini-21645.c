//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>

// Function to display the usage of the program
void displayUsage() {
    printf("Usage: checksum_calculator <filename>\n");
}

// Function to calculate the checksum of a file
unsigned long calculateChecksum(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    unsigned long checksum = 0;
    int ch;

    // Read each character from the file and add their ASCII values
    while ((ch = fgetc(file)) != EOF) {
        checksum += (unsigned char)ch;  // Cast to unsigned char for proper handling of byte values
    }

    fclose(file);
    return checksum;
}

// Function to print the checksum
void printChecksum(const char *filename, unsigned long checksum) {
    printf("Checksum for file '%s': %lu\n", filename, checksum);
}

// Main function that ties everything together
int main(int argc, char *argv[]) {
    // Check for the correct number of arguments
    if (argc != 2) {
        displayUsage();
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    
    // Calculate the checksum
    unsigned long checksum = calculateChecksum(filename);
    
    // Print the result
    printChecksum(filename, checksum);
    
    return EXIT_SUCCESS;
}