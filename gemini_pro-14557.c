//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHUNK_SIZE 1024

// Function to calculate the checksum of a file
unsigned int checksum(FILE *fp) {
    unsigned int sum = 0;
    unsigned char buffer[CHUNK_SIZE];
    size_t bytes_read;

    // Read the file in chunks and update the checksum
    while ((bytes_read = fread(buffer, 1, CHUNK_SIZE, fp)) > 0) {
        for (size_t i = 0; i < bytes_read; i++) {
            sum += buffer[i];
        }
    }

    return sum;
}

// Function to print the usage information
void usage(char *progname) {
    printf("Usage: %s <filename>\n", progname);
    printf("Calculates the checksum of a file.\n");
    exit(1);
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the correct number of arguments was provided
    if (argc != 2) {
        usage(argv[0]);
    }

    // Open the file
    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    // Calculate the checksum of the file
    unsigned int sum = checksum(fp);

    // Close the file
    fclose(fp);

    // Print the checksum
    printf("Checksum: %u\n", sum);

    return 0;
}