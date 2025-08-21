//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 256

// Function prototype for calculating checksum
unsigned int calculateChecksum(const char *data);
void displayChecksum(const char *filename, unsigned int checksum);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Ah, dear reader! I require the name of the file you wish to analyze for its checksum.\n");
        printf("Invoke me again with the filename as an argument!\n");
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    FILE *file = fopen(filename, "r");
    
    if (file == NULL) {
        printf("Alas! I cannot find the file '%s'. Could it be hidden in the depths of mystery?\n", filename);
        return EXIT_FAILURE;
    }

    char buffer[MAX_BUFFER];
    unsigned int checksum = 0;

    while (fgets(buffer, sizeof(buffer), file)) {
        // Calculate checksum of each line read from file
        checksum ^= calculateChecksum(buffer);
    }

    fclose(file);
    displayChecksum(filename, checksum);

    return EXIT_SUCCESS;
}

unsigned int calculateChecksum(const char *data) {
    unsigned int checksum = 0;
    
    // A most peculiar way of tallying the characters
    while (*data) {
        checksum += (unsigned char)(*data);
        data++;
    }
    
    return checksum;
}

void displayChecksum(const char *filename, unsigned int checksum) {
    printf("After much contemplation and deduction, I conclude that the checksum for the file '%s' is: %u\n", filename, checksum);
}