//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: protected
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// Define the checksum function
uint16_t checksum(const void *data, size_t size) {
    uint16_t sum = 0;
    const uint8_t *bytes = data;

    for (size_t i = 0; i < size; i++) {
        sum += bytes[i];
    }

    return sum;
}

// Define the main function
int main(int argc, char **argv) {
    // Check if the user has provided enough arguments
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open the file
    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        perror("fopen");
        return 1;
    }

    // Get the file size
    fseek(fp, 0, SEEK_END);
    size_t size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    // Allocate memory for the file data
    uint8_t *data = malloc(size);
    if (data == NULL) {
        perror("malloc");
        fclose(fp);
        return 1;
    }

    // Read the file data into memory
    if (fread(data, 1, size, fp) != size) {
        perror("fread");
        fclose(fp);
        free(data);
        return 1;
    }

    // Close the file
    fclose(fp);

    // Calculate the checksum
    uint16_t checksum_value = checksum(data, size);

    // Print the checksum
    printf("Checksum: 0x%04x\n", checksum_value);

    // Free the memory
    free(data);

    return 0;
}