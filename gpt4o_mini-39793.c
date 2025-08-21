//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A function to calculate the checksum of a given string
unsigned int calculate_checksum(const char *data) {
    unsigned int checksum = 0;
    while (*data) {
        checksum += *data++;
    }
    return checksum;
}

// Function to read a file and calculate checksum
unsigned int calculate_file_checksum(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return 0;
    }

    unsigned int checksum = 0;
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), file)) {
        checksum += calculate_checksum(buffer);
    }

    fclose(file);
    return checksum;
}

// Function to display the checksum result with some flair
void display_checksum(const char *filename, unsigned int checksum) {
    printf("------------------------------------------------\n");
    printf("                       Checksum                  \n");
    printf(" File Name: %s\n", filename);
    printf(" Checksum: %u\n", checksum);
    printf("------------------------------------------------\n");
}

int main(int argc, char **argv) {
    // Checking for the correct number of arguments
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Calculate checksum for the provided file
    unsigned int checksum = calculate_file_checksum(argv[1]);
    if (checksum == 0) {
        fprintf(stderr, "Failed to calculate checksum for %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    // Display the result
    display_checksum(argv[1], checksum);
    return EXIT_SUCCESS;
}