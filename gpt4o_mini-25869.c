//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function declarations
unsigned int calculate_checksum(const char *data, size_t length);
void print_usage(const char *program_name);
void read_file(const char *filename);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    for (int i = 1; i < argc; i++) {
        read_file(argv[i]);
    }

    return EXIT_SUCCESS;
}

// Function to calculate checksum of a given data
unsigned int calculate_checksum(const char *data, size_t length) {
    unsigned int checksum = 0;
    for (size_t i = 0; i < length; i++) {
        checksum += (unsigned char)data[i];
    }
    return checksum;
}

// Function to print usage of the program
void print_usage(const char *program_name) {
    printf("Usage: %s [files...]\n", program_name);
    printf("Calculates and prints the checksum of the file contents\n");
}

// Function to read a file and compute checksum
void read_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *buffer = malloc(length);
    if (buffer == NULL) {
        perror("Memory allocation failed");
        fclose(file);
        return;
    }

    fread(buffer, 1, length, file);
    fclose(file);

    unsigned int checksum = calculate_checksum(buffer, length);
    printf("File: %s | Checksum: %u\n", filename, checksum);

    free(buffer);
}