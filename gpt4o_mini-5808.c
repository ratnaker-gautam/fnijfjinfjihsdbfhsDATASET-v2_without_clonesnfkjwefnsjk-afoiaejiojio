//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define MAX_FILENAME_LENGTH 256

// Function to calculate the checksum
uint32_t calculate_checksum(FILE *file) {
    uint32_t checksum = 0;
    uint8_t byte;

    // Read the file byte by byte and calculate the checksum
    while (fread(&byte, sizeof(uint8_t), 1, file) == 1) {
        checksum += byte; // Simple addition for checksum calculation
    }

    return checksum;
}

void display_usage() {
    printf("---------------------------------------------------\n");
    printf("            Checksum Calculator                   \n");
    printf("---------------------------------------------------\n");
    printf("Usage: checksum_calculator <filename>           \n");
    printf("---------------------------------------------------\n");
    printf("This program computes a simple checksum of the     \n");
    printf("specified file by summing the values of its bytes. \n");
    printf("---------------------------------------------------\n");
}

int main(int argc, char *argv[]) {
    // Check for the correct number of arguments
    if (argc != 2) {
        display_usage();
        return EXIT_FAILURE; // Exit with failure if arguments are not correct
    }

    char filename[MAX_FILENAME_LENGTH];
    snprintf(filename, MAX_FILENAME_LENGTH, "%s", argv[1]);

    // Open the file in binary mode
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE; // Exit on error
    }

    printf("Calculating checksum for file: %s...\n", filename);

    // Calculate the checksum
    uint32_t checksum = calculate_checksum(file);

    // Close the file
    fclose(file);

    // Display the result
    printf("Checksum for '%s': 0x%08X\n", filename, checksum);
    printf("----------- Calculation Completed! ---------------\n");

    return EXIT_SUCCESS; // End on a successful note!
}