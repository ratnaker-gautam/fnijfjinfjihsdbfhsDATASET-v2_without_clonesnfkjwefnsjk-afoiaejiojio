//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

// Calculate the checksum of the given data
unsigned short calculate_checksum(const void *data, size_t length) {
    unsigned short checksum = 0;

    // Iterate over the data and add the bytes to the checksum
    for (size_t i = 0; i < length; i++) {
        checksum += ((unsigned char *)data)[i];
    }

    // Fold the checksum into a 16-bit value
    checksum = (checksum >> 16) + (checksum & 0xFFFF);
    checksum += (checksum >> 16);

    // Return the checksum
    return checksum;
}

// Print the checksum of the given data
void print_checksum(const void *data, size_t length) {
    unsigned short checksum = calculate_checksum(data, length);

    // Print the checksum in hexadecimal format
    printf("Checksum: 0x%04X\n", checksum);
}

// Main function
int main(int argc, char **argv) {
    // Check if the user has provided a filename
    if (argc < 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the file
    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Get the file size
    fseek(file, 0, SEEK_END);
    size_t length = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Read the data from the file
    void *data = malloc(length);
    if (data == NULL) {
        perror("malloc");
        fclose(file);
        return EXIT_FAILURE;
    }
    fread(data, 1, length, file);
    fclose(file);

    // Calculate the checksum of the data
    print_checksum(data, length);

    // Free the memory
    free(data);

    return EXIT_SUCCESS;
}