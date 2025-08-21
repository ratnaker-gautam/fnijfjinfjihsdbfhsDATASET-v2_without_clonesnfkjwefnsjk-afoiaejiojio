//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 1024

// Function prototypes
unsigned long calculate_checksum(const char *filename);
void print_usage(const char* program_name);

int main(int argc, char *argv[]) {
    // Check for proper number of arguments
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    unsigned long checksum = calculate_checksum(filename);
    
    if (checksum != (unsigned long)-1) {
        printf("Checksum of file '%s': %lx\n", filename, checksum);
    } else {
        fprintf(stderr, "Error reading file '%s'\n", filename);
    }

    return EXIT_SUCCESS;
}

// Function to calculate the checksum of a file
unsigned long calculate_checksum(const char *filename) {
    FILE *file = fopen(filename, "rb");  // Open file in binary mode
    if (!file) {
        perror("Failed to open file");
        return (unsigned long)-1;
    }

    unsigned char buffer[BUFFER_SIZE];
    size_t bytesRead;
    unsigned long checksum = 0;

    // Read file in chunks and calculate checksum
    while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
        for (size_t i = 0; i < bytesRead; ++i) {
            checksum ^= buffer[i];  // Simple XOR for checksum
        }
    }

    if (ferror(file)) {
        perror("Error reading file");
        fclose(file);
        return (unsigned long)-1;
    }

    fclose(file);
    return checksum;
}

// Function to print program usage
void print_usage(const char* program_name) {
    fprintf(stderr, "Usage: %s <filename>\n", program_name);
    fprintf(stderr, "Calculate the checksum of the specified file.\n");
}