//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define BUFFER_SIZE 1024

// Function to calculate checksum
uint32_t calculate_checksum(FILE *file) {
    uint32_t checksum = 0;
    unsigned char buffer[BUFFER_SIZE];
    size_t bytesRead;

    // Read file in chunks
    while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
        for (size_t i = 0; i < bytesRead; i++) {
            checksum += buffer[i];  // Simple checksum calculation (sum of bytes)
        }
    }

    return checksum;
}

// Function to display the checksum
void display_checksum(const char *filename, uint32_t checksum) {
    printf("Checksum for file '%s' is: 0x%X\n", filename, checksum);
}

// Function to handle file opening and error checking
FILE *open_file(const char *filename) {
    FILE *file = fopen(filename, "rb");  // Open file in binary mode
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
    return file;
}

// Function to prompt for filename
void prompt_for_filename(char *filename, size_t size) {
    printf("Enter the filename to calculate checksum: ");
    fgets(filename, size, stdin);
    filename[strcspn(filename, "\n")] = 0;  // Remove newline character
}

// Main function
int main() {
    char filename[256];
    uint32_t checksum;

    // Prompt user for file
    prompt_for_filename(filename, sizeof(filename));

    // Open file
    FILE *file = open_file(filename);

    // Calculate checksum
    checksum = calculate_checksum(file);

    // Close the file
    fclose(file);

    // Display checksum result
    display_checksum(filename, checksum);
    
    return 0;
}