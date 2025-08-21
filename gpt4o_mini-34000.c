//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

unsigned int calculate_checksum(const char *data, size_t length) {
    unsigned int checksum = 0;
    for (size_t i = 0; i < length; i++) {
        checksum += (unsigned char)data[i];
    }
    return checksum;
}

void print_usage(const char *program_name) {
    printf("Usage: %s <filename>\n", program_name);
    printf("Calculates and prints the checksum of the file specified.\n");
}

void calculate_file_checksum(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char buffer[BUFFER_SIZE];
    unsigned int total_checksum = 0;
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
        total_checksum += calculate_checksum(buffer, bytes_read);
    }

    if (ferror(file)) {
        perror("Error reading file");
    } else {
        printf("Checksum for file '%s': %u\n", filename, total_checksum);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    calculate_file_checksum(argv[1]);
    return EXIT_SUCCESS;
}