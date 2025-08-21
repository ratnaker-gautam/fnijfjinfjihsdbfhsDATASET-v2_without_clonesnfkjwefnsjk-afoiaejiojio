//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 4096

unsigned long calculate_checksum(FILE *file) {
    unsigned long checksum = 0;
    unsigned char buffer[BUFFER_SIZE];
    size_t bytesRead;

    // Read the file in chunks
    while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
        for (size_t i = 0; i < bytesRead; i++) {
            checksum += buffer[i]; // Simple checksum calculation
        }
    }

    if (ferror(file)) {
        perror("Error reading file");
        return -1;
    }

    return checksum;
}

void print_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <filename>\n", program_name);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    FILE *file = fopen(filename, "rb");

    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    unsigned long checksum = calculate_checksum(file);
    fclose(file);

    if (checksum == -1) {
        return EXIT_FAILURE; // An error occurred during checksum calculation
    }

    printf("Checksum for file '%s': %lu\n", filename, checksum);
    return EXIT_SUCCESS;
}