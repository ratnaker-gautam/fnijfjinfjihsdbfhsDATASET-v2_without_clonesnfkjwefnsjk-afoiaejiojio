//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>

// Function prototypes
unsigned long calculateChecksum(const char *filename);
void printChecksum(unsigned long checksum);
int isFileValid(const char *filename);
void displayUsage();

int main(int argc, char *argv[]) {
    if (argc != 2) {
        displayUsage();
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];

    if (!isFileValid(filename)) {
        fprintf(stderr, "Error: File '%s' does not exist or cannot be opened.\n", filename);
        return EXIT_FAILURE;
    }

    unsigned long checksum = calculateChecksum(filename);
    printChecksum(checksum);

    return EXIT_SUCCESS;
}

// Function to calculate checksum using XOR
unsigned long calculateChecksum(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    unsigned long checksum = 0;
    int byte;
    
    while ((byte = fgetc(file)) != EOF) {
        checksum ^= (unsigned long)byte; // XOR each byte to calculate checksum
    }

    fclose(file);
    return checksum;
}

// Function to print the checksum in hexadecimal format
void printChecksum(unsigned long checksum) {
    printf("Checksum: 0x%lX\n", checksum);
}

// Function to check if the file is valid
int isFileValid(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file) {
        fclose(file);
        return 1; // File exists
    }
    return 0; // File does not exist
}

// Function to display usage instructions
void displayUsage() {
    printf("Usage: checksum_calculator <filename>\n");
    printf("Calculates the checksum of the specified file using XOR.\n");
}