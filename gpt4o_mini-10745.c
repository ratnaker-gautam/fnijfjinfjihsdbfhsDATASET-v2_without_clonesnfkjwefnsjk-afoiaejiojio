//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
unsigned int calculate_checksum(const char *data, size_t length);
void read_file_contents(const char *filename, char **buffer, size_t *length);
void print_usage(const char *program_name);
void handle_error(const char *message);

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    char *file_contents = NULL;
    size_t file_length = 0;

    // Read file contents
    read_file_contents(filename, &file_contents, &file_length);

    // Calculate checksum
    unsigned int checksum = calculate_checksum(file_contents, file_length);
    printf("Checksum of file '%s': %u\n", filename, checksum);

    // Clean up
    free(file_contents);
    return EXIT_SUCCESS;
}

// Function to print usage instructions
void print_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <filename>\n", program_name);
    fprintf(stderr, "Calculate checksum of the given file.\n");
}

// Function to handle errors
void handle_error(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

// Function to read the contents of a file
void read_file_contents(const char *filename, char **buffer, size_t *length) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        handle_error("Failed to open file");
    }

    // Move to the end of the file
    fseek(file, 0, SEEK_END);
    *length = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Allocate buffer for file contents
    *buffer = (char *)malloc(*length);
    if (!*buffer) {
        fclose(file);
        handle_error("Failed to allocate memory for file contents");
    }

    // Read file into buffer
    size_t read_length = fread(*buffer, 1, *length, file);
    if (read_length != *length) {
        free(*buffer);
        fclose(file);
        handle_error("Failed to read the full file contents");
    }

    fclose(file);
}

// Function to calculate checksum
unsigned int calculate_checksum(const char *data, size_t length) {
    unsigned int checksum = 0;

    for (size_t i = 0; i < length; i++) {
        checksum += (unsigned char)data[i];
    }

    return checksum;
}