//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILENAME 100
#define MAX_BUFFER 256

// Function to read data from a file
void readFile(const char* filename) {
    FILE *file;
    char buffer[MAX_BUFFER];

    // Attempt to open the file
    file = fopen(filename, "r");
    
    // Error handling for file opening
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file '%s'. Please check the filename and try again.\n", filename);
        exit(EXIT_FAILURE);
    }

    // Read the file line by line
    while (fgets(buffer, MAX_BUFFER, file) != NULL) {
        printf("%s", buffer);
    }

    // Close the file and handle any potential errors
    if (fclose(file) != 0) {
        fprintf(stderr, "Error: Could not close file '%s'.\n", filename);
        exit(EXIT_FAILURE);
    }
}

// Function to write data to a file
void writeFile(const char* filename, const char* content) {
    FILE *file;

    // Attempt to open the file for writing
    file = fopen(filename, "w");
    
    // Error handling for file opening
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file '%s' for writing. Please check the filename and try again.\n", filename);
        exit(EXIT_FAILURE);
    }

    // Write content to the file and check for errors
    if (fputs(content, file) == EOF) {
        fprintf(stderr, "Error: Writing to file '%s' failed.\n", filename);
        fclose(file); // Close the file
        exit(EXIT_FAILURE);
    }

    // Close the file and check for errors
    if (fclose(file) != 0) {
        fprintf(stderr, "Error: Could not close file '%s' after writing.\n", filename);
        exit(EXIT_FAILURE);
    }
}

// Main function to demonstrate file reading and writing
int main() {
    char filename[MAX_FILENAME];
    char content[MAX_BUFFER];

    // Prompt user to enter a filename
    printf("Enter the filename to write to: ");
    if (fgets(filename, sizeof(filename), stdin) == NULL) {
        fprintf(stderr, "Error: Failed to read filename. Exiting.\n");
        exit(EXIT_FAILURE);
    }
    
    // Remove newline character from the filename
    filename[strcspn(filename, "\n")] = 0;

    // Prompt user for content to write to the file
    printf("Enter content to write to the file: ");
    if (fgets(content, sizeof(content), stdin) == NULL) {
        fprintf(stderr, "Error: Failed to read content. Exiting.\n");
        exit(EXIT_FAILURE);
    }

    // Write the content to the specified file
    writeFile(filename, content);

    // Read and display the file contents
    printf("Contents of '%s':\n", filename);
    readFile(filename);

    return 0;
}