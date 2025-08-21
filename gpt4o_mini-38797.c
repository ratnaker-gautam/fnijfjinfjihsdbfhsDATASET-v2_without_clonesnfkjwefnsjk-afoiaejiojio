//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

// Function to compute the checksum
unsigned long calculate_checksum(FILE *file) {
    unsigned long checksum = 0;
    unsigned char buffer[1024];
    size_t bytesRead;

    // Read the file in chunks
    while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        for (size_t i = 0; i < bytesRead; i++) {
            checksum += buffer[i]; // Add each byte to the checksum
        }
    }

    if (ferror(file)) {
        perror("Error reading file");
        return -1;
    }

    return checksum;
}

// Function to display the checksum
void display_checksum(const char *filename, unsigned long checksum) {
    printf("Checksum for file '%s': %lu\n", filename, checksum);
}

int main(int argc, char *argv[]) {
    // A moment to breathe! Grab a cup of tea.
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1; // A subtle exit for our input mishap
    }

    const char *filename = argv[1];
    FILE *file = fopen(filename, "rb");

    // Time to check if the file opens well!
    if (!file) {
        perror("Could not open file");
        return 1;
    }

    // Let's roll our checksum calculation!
    unsigned long checksum = calculate_checksum(file);
    fclose(file); // Don't forget to close the file!

    if (checksum == -1) {
        return 1; // If there was an error, time to escape
    }

    // Show the final checksum, what a journey!
    display_checksum(filename, checksum);
    
    // Final words before we wrap up the adventure
    printf("Checksum calculation completed successfully.\n");
    
    return 0; // Alas, we exit gracefully.
}