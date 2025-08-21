//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Function prototypes
uint32_t calculateChecksum(const char *data, size_t length);
void readFile(const char *filename);
void showUsage(const char *programName);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        showUsage(argv[0]);
        return EXIT_FAILURE;
    }

    readFile(argv[1]);
    return EXIT_SUCCESS;
}

// Function to display usage instructions
void showUsage(const char *programName) {
    printf("Usage: %s <filename>\n", programName);
    printf("Calculates and displays the checksum of the specified file.\n");
}

// Function to read a file and calculate its checksum
void readFile(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    // Move to the end of the file to get the file size
    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    rewind(file);

    // Allocate memory to hold the file data
    char *buffer = (char *)malloc(fileSize);
    if (buffer == NULL) {
        perror("Error allocating memory");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    // Read the file data into the buffer
    fread(buffer, sizeof(char), fileSize, file);
    fclose(file);

    // Calculate the checksum
    uint32_t checksum = calculateChecksum(buffer, fileSize);
    printf("Checksum for file '%s': %u\n", filename, checksum);
    
    // Free allocated memory
    free(buffer);
}

// Function to calculate a simple checksum using addition
uint32_t calculateChecksum(const char *data, size_t length) {
    uint32_t checksum = 0;
    for (size_t i = 0; i < length; i++) {
        checksum += (unsigned char)data[i];
    }
    return checksum;
}