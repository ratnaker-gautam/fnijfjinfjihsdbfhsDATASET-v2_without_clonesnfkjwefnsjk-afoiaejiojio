//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// A simple checksum calculator that takes an array of bytes and returns a 16-bit checksum.
uint16_t checksum(const uint8_t *data, size_t len) {
    uint16_t sum = 0;
    for (size_t i = 0; i < len; i++) {
        sum += data[i];
    }
    return sum;
}

// A simple example of how to use the checksum calculator.
int main(int argc, char **argv) {
    // Check if the user has provided a filename.
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the file.
    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Get the file size.
    fseek(fp, 0, SEEK_END);
    size_t filesize = ftell(fp);
    rewind(fp);

    // Allocate a buffer to hold the file data.
    uint8_t *data = malloc(filesize);
    if (data == NULL) {
        perror("malloc");
        fclose(fp);
        return EXIT_FAILURE;
    }

    // Read the file data into the buffer.
    if (fread(data, 1, filesize, fp) != filesize) {
        perror("fread");
        fclose(fp);
        free(data);
        return EXIT_FAILURE;
    }

    // Close the file.
    fclose(fp);

    // Calculate the checksum of the file data.
    uint16_t checksum_value = checksum(data, filesize);

    // Print the checksum value to the console.
    printf("Checksum: %04x\n", checksum_value);

    // Free the buffer.
    free(data);

    return EXIT_SUCCESS;
}