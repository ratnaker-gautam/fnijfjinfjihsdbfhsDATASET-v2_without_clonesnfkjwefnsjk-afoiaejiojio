//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

// Function prototypes
unsigned long calculateChecksum(const char *data);
void getUserInput(char *buffer, size_t size);
void displayChecksum(unsigned long checksum, const char *filename);

int main() {
    char inputBuffer[MAX_BUFFER_SIZE];
    char filename[256];
    unsigned long checksum;

    printf("Welcome to the C Checksum Calculator!\n");
    printf("Please enter the filename to check (or type 'exit' to quit): ");
    getUserInput(filename, sizeof(filename));

    // Check for exit command
    while (strcmp(filename, "exit") != 0) {
        // Open the file for reading
        FILE *file = fopen(filename, "r");
        if (file == NULL) {
            perror("Error opening file");
            printf("Please enter another filename (or type 'exit' to quit): ");
            getUserInput(filename, sizeof(filename));
            continue;
        }

        // Read the file content into a buffer
        memset(inputBuffer, 0, sizeof(inputBuffer));
        fread(inputBuffer, sizeof(char), sizeof(inputBuffer) - 1, file);
        fclose(file);

        // Calculate the checksum of the file content
        checksum = calculateChecksum(inputBuffer);
        displayChecksum(checksum, filename);

        printf("Please enter another filename (or type 'exit' to quit): ");
        getUserInput(filename, sizeof(filename));
    }

    printf("Exiting the Checksum Calculator. Goodbye!\n");
    return 0;
}

unsigned long calculateChecksum(const char *data) {
    unsigned long checksum = 0;
    size_t length = strlen(data);
    
    for (size_t i = 0; i < length; ++i) {
        checksum += (unsigned char)data[i]; // Accumulate ASCII values
    }
    return checksum;
}

void getUserInput(char *buffer, size_t size) {
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove the newline character
    }
}

void displayChecksum(unsigned long checksum, const char *filename) {
    printf("The checksum of file '%s' is: %lu\n", filename, checksum);
}