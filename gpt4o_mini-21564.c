//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function declarations
void calculateChecksum(const char *filename);
unsigned long computeChecksum(FILE *file);
void reportChecksum(const char *filename, unsigned long checksum);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file1> <file2> ... <fileN>\n", argv[0]);
        return EXIT_FAILURE;
    }

    for (int i = 1; i < argc; i++) {
        calculateChecksum(argv[i]);
    }

    return EXIT_SUCCESS;
}

// Function to calculate checksum for a specified file
void calculateChecksum(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    unsigned long checksum = computeChecksum(file);
    reportChecksum(filename, checksum);
    fclose(file);
}

// Function to compute checksum
unsigned long computeChecksum(FILE *file) {
    unsigned long checksum = 0;
    int byte;

    while ((byte = fgetc(file)) != EOF) {
        checksum += (unsigned char)byte; // Cast to unsigned char to avoid negative values
    }

    return checksum;
}

// Function to report the checksum
void reportChecksum(const char *filename, unsigned long checksum) {
    printf("Checksum for file '%s': %lu\n", filename, checksum);
}