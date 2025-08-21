//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>

// Function prototypes
void printUsage(const char *progName);
int calculateChecksum(FILE *file);
void handleFileError(const char *fileName);

int main(int argc, char *argv[]) {
    // Check command line arguments
    if (argc != 2) {
        printUsage(argv[0]);
        return EXIT_FAILURE;
    }

    // Open the file for reading
    const char *fileName = argv[1];
    FILE *file = fopen(fileName, "rb");
    if (!file) {
        handleFileError(fileName);
        return EXIT_FAILURE;
    }

    // Calculate the checksum
    int checksum = calculateChecksum(file);

    // Close the file
    fclose(file);

    // Print the checksum result
    printf("Checksum of file '%s': %d\n", fileName, checksum);

    return EXIT_SUCCESS;
}

// Function to display usage instructions
void printUsage(const char *progName) {
    printf("Usage: %s <filename>\n", progName);
    printf("Calculate the checksum of the specified file.\n");
}

// Function to calculate the checksum of a file
int calculateChecksum(FILE *file) {
    unsigned char byte;
    int checksum = 0;

    // Read each byte and update checksum
    while(fread(&byte, sizeof(unsigned char), 1, file) == 1) {
        checksum += byte;
    }

    return checksum;
}

// Function to handle file opening errors
void handleFileError(const char *fileName) {
    perror("Error opening file");
    printf("File '%s' could not be opened. Please check if the file exists and you have permission to access it.\n", fileName);
}