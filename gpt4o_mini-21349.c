//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define BUFFER_SIZE 1024

// Function to calculate checksum
uint32_t calculate_checksum(FILE *file) {
    uint32_t checksum = 0;
    uint8_t buffer[BUFFER_SIZE];
    size_t bytes_read;

    // Read the file in chunks to calculate checksum
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        for (size_t i = 0; i < bytes_read; i++) {
            checksum += buffer[i];
        }
    }

    return checksum;
}

// Function to display the result in a peaceful format
void display_checksum(const char *filename, uint32_t checksum) {
    printf("🌼 Peaceful Checksum Calculator 🌼\n");
    printf("**********************************\n");
    printf("File: %s\n", filename);
    printf("Checksum: 0x%08X\n", checksum);
    printf("**********************************\n");
    printf("✨ Thank you for using this serene tool! ✨\n");
}

int main(int argc, char *argv[]) {
    // Check if the user provided a filename
    if (argc < 2) {
        fprintf(stderr, "⚠️  Please provide a file name to calculate the checksum.\n");
        return EXIT_FAILURE;
    }
    
    // Open the file for reading
    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("🚫 Error opening file");
        return EXIT_FAILURE;
    }

    // Calculate the checksum
    uint32_t checksum = calculate_checksum(file);
    fclose(file);

    // Display the checksum in a friendly format
    display_checksum(argv[1], checksum);
    
    return EXIT_SUCCESS;
}