//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define MAX_BLOCK_SIZE 1024  // maximum size of data block to checksum
#define CHECKSUM_SIZE 4       // size of checksum in bytes (32 bits)

// Calculate the checksum of a data block using the Adler-32 algorithm
uint32_t adler32(const uint8_t *data, size_t len) {
    uint32_t a = 1, b = 0;
    size_t i;

    for (i = 0; i < len; i++) {
        a = (a + data[i]) % 65521;
        b = (b + a) % 65521;
    }

    return (b << 16) | a;
}

// Calculate the checksum of a file using the Adler-32 algorithm
uint32_t checksum_file(const char *filename) {
    FILE *fp;
    uint8_t buffer[MAX_BLOCK_SIZE];
    size_t bytes_read;
    uint32_t checksum = 0;

    // Open the file
    fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        return 0;
    }

    // Read the file in blocks and calculate the checksum
    while ((bytes_read = fread(buffer, 1, MAX_BLOCK_SIZE, fp)) > 0) {
        checksum = adler32(buffer, bytes_read);
    }

    // Close the file
    fclose(fp);

    // Return the checksum
    return checksum;
}

// Print a usage message and exit
void usage() {
    printf("Usage: checksum_calculator <filename>\n");
    exit(EXIT_FAILURE);
}

// Main function
int main(int argc, char **argv) {
    uint32_t checksum;

    // Check for the correct number of arguments
    if (argc != 2) {
        usage();
    }

    // Calculate the checksum of the file
    checksum = checksum_file(argv[1]);

    // Print the checksum
    printf("Checksum: 0x%08x\n", checksum);

    return EXIT_SUCCESS;
}