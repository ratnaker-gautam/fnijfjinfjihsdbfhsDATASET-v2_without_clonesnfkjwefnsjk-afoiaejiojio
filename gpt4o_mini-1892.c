//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILENAME_LENGTH 255
#define BUFFER_SIZE 1024

// Function to calculate the checksum of a file
unsigned long calculate_checksum(FILE *file) {
    unsigned long checksum = 0;
    char buffer[BUFFER_SIZE];
    size_t bytesRead;

    // Read the file in chunks
    while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
        for (size_t i = 0; i < bytesRead; i++) {
            checksum += buffer[i];
        }
    }

    // Handle errors during file reading
    if (ferror(file)) {
        perror("Error reading the file");
        return 0;
    }

    return checksum;
}

// Function to prompt the user for a filename
void get_filename(char *filename) {
    printf("Enter the path of the file to calculate the checksum: ");
    fgets(filename, MAX_FILENAME_LENGTH, stdin);
    
    // Remove newline character from the input string
    size_t len = strlen(filename);
    if (len > 0 && filename[len - 1] == '\n') {
        filename[len - 1] = '\0';
    }
}

// Function to open the file and calculate the checksum
void process_file(const char *filename) {
    FILE *file = fopen(filename, "rb");
    
    if (file == NULL) {
        perror("Failed to open the file");
        return;
    }

    unsigned long checksum = calculate_checksum(file);
    fclose(file);

    printf("Checksum for file '%s': %lu\n", filename, checksum);
}

// Main function
int main() {
    char filename[MAX_FILENAME_LENGTH];
    char choice;

    printf("Welcome to the Checksum Calculator!\n");
    
    do {
        get_filename(filename);
        process_file(filename);

        // Prompt to calculate checksum for another file
        printf("Would you like to calculate checksum for another file? (y/n): ");
        choice = getchar();
        while (getchar() != '\n'); // Clear input buffer
    } while (choice == 'y' || choice == 'Y');

    printf("Thank you for using the Checksum Calculator. Goodbye!\n");
    return 0;
}