//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Function prototypes
unsigned int calculate_checksum(const char *data, size_t length);
void print_usage(const char *program_name);

int main(int argc, char *argv[]) {
    // Check if the correct number of arguments were provided
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    // Open the file in read mode
    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Find the size of the file
    fseek(file, 0, SEEK_END);
    size_t file_size = ftell(file);
    rewind(file);

    // Allocate memory to hold the file data
    char *data = (char *)malloc(file_size);
    if (data == NULL) {
        perror("Memory allocation failed");
        fclose(file);
        return EXIT_FAILURE;
    }

    // Read the file data into the allocated memory
    size_t bytes_read = fread(data, 1, file_size, file);
    if (bytes_read != file_size) {
        perror("Error reading file");
        free(data);
        fclose(file);
        return EXIT_FAILURE;
    }

    // Calculate the checksum
    unsigned int checksum = calculate_checksum(data, file_size);
    printf("Checksum of file '%s': %u\n", argv[1], checksum);

    // Clean up
    free(data);
    fclose(file);
    return EXIT_SUCCESS;
}

// This function calculates a simple checksum by summing the ASCII values of the characters in the input data
unsigned int calculate_checksum(const char *data, size_t length) {
    unsigned int checksum = 0;
    for (size_t i = 0; i < length; i++) {
        checksum += (unsigned int)data[i];
    }
    return checksum;
}

// This function prints usage information
void print_usage(const char *program_name) {
    printf("Usage: %s <filename>\n", program_name);
    printf("Calculates the checksum of the specified file.\n");
}