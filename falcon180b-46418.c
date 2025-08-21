//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1000000 // Maximum file size in bytes

// Function to calculate the checksum of a given file
unsigned int calculateChecksum(FILE* file) {
    unsigned int checksum = 0;
    char buffer[MAX_FILE_SIZE];
    size_t bytesRead;

    while ((bytesRead = fread(buffer, 1, MAX_FILE_SIZE, file)) > 0) {
        for (int i = 0; i < bytesRead; i++) {
            checksum += buffer[i];
        }
    }

    return checksum;
}

// Function to write the checksum to a file
void writeChecksum(FILE* file, unsigned int checksum) {
    fseek(file, 0, SEEK_SET);
    fwrite(&checksum, sizeof(unsigned int), 1, file);
}

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage: %s [input_file] [output_file]\n", argv[0]);
        return 1;
    }

    FILE* inputFile = fopen(argv[1], "rb");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    FILE* outputFile = fopen(argv[2], "wb");
    if (outputFile == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(inputFile);
        return 1;
    }

    unsigned int checksum = calculateChecksum(inputFile);
    writeChecksum(outputFile, checksum);

    fclose(inputFile);
    fclose(outputFile);

    printf("Checksum calculated and written to output file.\n");

    return 0;
}