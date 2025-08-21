//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate checksum
unsigned long calculate_checksum(const char *data, size_t length) {
    unsigned long checksum = 0;
    for (size_t i = 0; i < length; i++) {
        checksum += data[i];
    }
    return checksum;
}

// Function to read file and calculate its checksum
unsigned long checksum_file(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file");
        return 0;
    }

    unsigned long checksum = 0;
    char buffer[1024];
    size_t bytesRead;

    while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        checksum += calculate_checksum(buffer, bytesRead);
    }

    fclose(file);
    return checksum;
}

// Main function to interact with user
int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    unsigned long checksum = checksum_file(filename);

    if (checksum == 0) {
        fprintf(stderr, "Checksum calculation failed.\n");
        return EXIT_FAILURE;
    }

    printf("Checksum of file '%s': %lu\n", filename, checksum);
    return EXIT_SUCCESS;
}