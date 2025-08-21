//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate checksum using simple additive method
unsigned int calculate_checksum(char *buffer, size_t length) {
    unsigned int checksum = 0; // Initialize checksum
    for (size_t i = 0; i < length; i++) {
        checksum += (unsigned char)buffer[i]; // Add ASCII value of each character
    }
    return checksum; // Return computed checksum
}

// Function to display usage information
void display_usage(char *program_name) {
    printf("Usage: %s <filename>\n", program_name);
    printf("Calculate and display the checksum of the contents of a file.\n");
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the correct number of command line arguments is provided
    if (argc != 2) {
        display_usage(argv[0]);
        return 1; // Return with error code
    }

    // Open the file provided in command line arguments
    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("Failed to open file");
        return 1; // Return with error code
    }

    // Memory allocation for file data
    fseek(file, 0, SEEK_END); // Move to end of file
    size_t file_length = ftell(file); // Get file size
    fseek(file, 0, SEEK_SET); // Move back to start of file

    char *buffer = malloc(file_length); // Allocate memory for file data
    if (!buffer) {
        perror("Memory allocation failed");
        fclose(file);
        return 1; // Return with error code
    }

    // Read file data into buffer
    size_t read_bytes = fread(buffer, 1, file_length, file);
    if (read_bytes != file_length) {
        perror("Failed to read file");
        free(buffer);
        fclose(file);
        return 1; // Return with error code
    }

    // Calculate the checksum
    unsigned int checksum = calculate_checksum(buffer, file_length);

    // Display the file information
    printf("File: %s\n", argv[1]);
    printf("Size: %zu bytes\n", file_length);
    printf("Checksum (Additive): %u\n", checksum);

    // Clean up
    free(buffer); // Free allocated memory
    fclose(file); // Close the file

    return 0; // Successful execution
}