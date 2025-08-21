//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 256

// Function declarations
void calculateChecksum(FILE *file, unsigned long *checksum);
void printChecksum(unsigned long checksum, const char *filename);
int openFile(const char *filename, FILE **file);
void closeFile(FILE *file);

// Main function handles input/output
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file;
    unsigned long checksum = 0;

    if (openFile(argv[1], &file) != 0) {
        return EXIT_FAILURE;
    }

    calculateChecksum(file, &checksum);
    printChecksum(checksum, argv[1]);

    closeFile(file);
    return EXIT_SUCCESS;
}

// Function to calculate the checksum of the file
void calculateChecksum(FILE *file, unsigned long *checksum) {
    char buffer[BUFFER_SIZE];
    size_t bytesRead;

    while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
        for (size_t i = 0; i < bytesRead; i++) {
            *checksum += buffer[i];
        }
    }
}

// Print the calculated checksum
void printChecksum(unsigned long checksum, const char *filename) {
    printf("Checksum for file '%s' is: %lu\n", filename, checksum);
}

// Function to open a file and handle errors
int openFile(const char *filename, FILE **file) {
    *file = fopen(filename, "rb");
    if (*file == NULL) {
        perror("Error opening file");
        return -1;
    }
    return 0;
}

// Function to close the file safely
void closeFile(FILE *file) {
    if (file != NULL) {
        fclose(file);
    }
}