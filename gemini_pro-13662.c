//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: realistic
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the checksum
uint16_t calculate_checksum(const uint8_t *data, size_t length) {
    uint16_t checksum = 0;
    for (size_t i = 0; i < length; i++) {
        checksum += data[i];
    }
    checksum = (checksum >> 8) | ((checksum & 0xFF) << 8);
    return checksum;
}

// Function to print the checksum in hex
void print_checksum(uint16_t checksum) {
    printf("Checksum: 0x%04X\n", checksum);
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user has provided a filename
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Get the filename
    char *filename = argv[1];

    // Open the file
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Get the file size
    fseek(fp, 0, SEEK_END);
    size_t file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    // Allocate memory for the file data
    uint8_t *data = malloc(file_size);
    if (data == NULL) {
        perror("malloc");
        fclose(fp);
        return EXIT_FAILURE;
    }

    // Read the file data
    size_t bytes_read = fread(data, 1, file_size, fp);
    if (bytes_read != file_size) {
        perror("fread");
        fclose(fp);
        free(data);
        return EXIT_FAILURE;
    }

    // Close the file
    fclose(fp);

    // Calculate the checksum
    uint16_t checksum = calculate_checksum(data, file_size);

    // Print the checksum
    print_checksum(checksum);

    // Free the memory
    free(data);

    return EXIT_SUCCESS;
}