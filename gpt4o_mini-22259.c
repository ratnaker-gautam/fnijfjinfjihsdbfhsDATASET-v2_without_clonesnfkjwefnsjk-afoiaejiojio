//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

// Function declarations
unsigned long calculate_checksum(const char *filename);
void print_usage(const char *program_name);
void display_file_contents(const char *filename);

int main(int argc, char *argv[]) {
    // Check for correct number of arguments
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];

    // Display the content of the file
    display_file_contents(filename);

    // Calculate and display the checksum
    unsigned long checksum = calculate_checksum(filename);
    printf("Checksum for file '%s': %lu\n", filename, checksum);

    return EXIT_SUCCESS;
}

// Function to calculate checksum
unsigned long calculate_checksum(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Error opening file");
        return 0;
    }

    unsigned long checksum = 0;
    unsigned char buffer[BUFFER_SIZE];
    size_t bytes_read;

    // Read the file in chunks
    while ((bytes_read = fread(buffer, sizeof(unsigned char), BUFFER_SIZE, file)) != 0) {
        for (size_t i = 0; i < bytes_read; i++) {
            // Simple checksum computation (sum of all bytes)
            checksum += buffer[i];
        }
    }

    fclose(file);
    return checksum;
}

// Function to print usage instructions
void print_usage(const char *program_name) {
    printf("Usage: %s <filename>\n", program_name);
    printf("Calculates and displays the checksum of the specified file.\n");
}

// Function to display the contents of the file
void display_file_contents(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    printf("Contents of file '%s':\n", filename);
    char c;
    while ((c = fgetc(file)) != EOF) {
        putchar(c);
    }
    printf("\n");
    fclose(file);
}