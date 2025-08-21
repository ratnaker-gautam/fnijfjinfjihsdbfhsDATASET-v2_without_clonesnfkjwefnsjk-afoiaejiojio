//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

// Function to calculate checksum
unsigned char calculate_checksum(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return 0;
    }

    unsigned char checksum = 0;
    int character;

    // Read each character from the file and update checksum
    while ((character = fgetc(file)) != EOF) {
        checksum += (unsigned char)character;
    }

    fclose(file);
    return checksum; // Return the calculated checksum
}

// Function to display usage
void display_usage() {
    printf("Usage: ./checksum_calculator <filename>\n");
    printf("This program calculates the checksum of the specified file.\n");
}

int main(int argc, char *argv[]) {
    // Check if the user provided the correct number of arguments
    if (argc != 2) {
        display_usage();
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];

    // Calculate checksum
    unsigned char checksum = calculate_checksum(filename);

    // Check if checksum is calculated without errors
    if (checksum == 0) {
        fprintf(stderr, "Failed to calculate checksum for the file: %s\n", filename);
        return EXIT_FAILURE;
    }

    // Output the checksum result
    printf("The checksum for file '%s' is: 0x%02X\n", filename, checksum);

    return EXIT_SUCCESS;
}