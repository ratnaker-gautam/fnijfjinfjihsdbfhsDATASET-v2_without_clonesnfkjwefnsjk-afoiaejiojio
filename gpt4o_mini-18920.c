//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
unsigned int calculateChecksum(const char *data, size_t length);
void readFile(const char *filename);
void printUsage(const char *programName);

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printUsage(argv[0]);
        return EXIT_FAILURE;
    }
    
    readFile(argv[1]);
    return EXIT_SUCCESS;
}

// Function to print usage instructions
void printUsage(const char *programName) {
    printf("Usage: %s <filename>\n", programName);
    printf("Please provide a valid file to compute the checksum.\n");
}

// Function to read a file and compute its checksum
void readFile(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        return;
    }

    fseek(file, 0, SEEK_END);
    size_t fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    char *buffer = (char *)malloc(fileSize);
    if (!buffer) {
        perror("Error allocating memory");
        fclose(file);
        return;
    }

    fread(buffer, 1, fileSize, file);
    fclose(file);

    unsigned int checksum = calculateChecksum(buffer, fileSize);
    printf("Checksum of file '%s': %u\n", filename, checksum);

    free(buffer);
}

// Function to calculate the checksum of a given data
unsigned int calculateChecksum(const char *data, size_t length) {
    unsigned int checksum = 0;

    for (size_t i = 0; i < length; ++i) {
        checksum += (unsigned char)data[i];
        checksum = (checksum & 0xFFFFFFFF); // Ensure checksum remains a 32-bit integer
    }

    return checksum;
}