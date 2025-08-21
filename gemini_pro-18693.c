//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 1024

// Calculate the checksum of a file
unsigned long calculate_checksum(char *filename) {
    FILE *fp;
    unsigned char buffer[BUF_SIZE];
    unsigned long checksum = 0;
    size_t bytes_read;

    // Open the file
    fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        return 0;
    }

    // Read the file in chunks
    while ((bytes_read = fread(buffer, 1, BUF_SIZE, fp)) > 0) {
        // Update the checksum
        for (size_t i = 0; i < bytes_read; i++) {
            checksum += buffer[i];
        }
    }

    // Close the file
    fclose(fp);

    return checksum;
}

// Print the usage message
void print_usage() {
    printf("Usage: checksum <filename>\n");
    printf("Calculates the checksum of a file.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage();
        return EXIT_FAILURE;
    }

    // Calculate the checksum of the file
    unsigned long checksum = calculate_checksum(argv[1]);

    // Print the checksum
    printf("Checksum: %lu\n", checksum);

    return EXIT_SUCCESS;
}