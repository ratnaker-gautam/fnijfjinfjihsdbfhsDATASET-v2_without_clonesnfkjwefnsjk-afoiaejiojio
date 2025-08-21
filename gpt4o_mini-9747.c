//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 1024

// Function to calculate checksum
unsigned char calculateChecksum(FILE *file) {
    int character;
    unsigned int sum = 0;
    
    // Read each character from file and calculate the sum of ASCII values
    while ((character = fgetc(file)) != EOF) {
        sum += character;
    }

    // Return checksum as a byte (modulus 256)
    return (unsigned char)(sum % 256);
}

// Function to display the checksum in hexadecimal format
void displayChecksum(unsigned char checksum) {
    printf("Checksum: 0x%02X\n", checksum);
}

// Function to handle file processing
void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    
    // Check if the file was opened successfully
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    // Calculate checksum
    unsigned char checksum = calculateChecksum(file);

    // Display the checksum
    displayChecksum(checksum);
    
    // Close file
    fclose(file);
}

// Function to display usage information
void displayUsage(const char *progName) {
    printf("Usage: %s <filename>\n", progName);
    printf("Calculates and displays the checksum of the specified file.\n");
}

// Main function
int main(int argc, char *argv[]) {
    // Check command line arguments
    if (argc != 2) {
        displayUsage(argv[0]);
        return EXIT_FAILURE;
    }

    // Process the specified file
    processFile(argv[1]);

    return EXIT_SUCCESS;
}