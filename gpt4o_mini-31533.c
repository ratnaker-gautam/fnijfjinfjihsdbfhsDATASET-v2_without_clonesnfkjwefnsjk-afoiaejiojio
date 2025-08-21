//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 256

// Function to write a string to a file
void writeToFile(const char *filename, const char *content) {
    FILE *file = fopen(filename, "a"); // Open in append mode

    if (file == NULL) {
        perror("Error opening file for writing");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "%s\n", content);
    fclose(file);
}

// Function to read from a file and display its content to the console
void readFromFile(const char *filename) {
    FILE *file = fopen(filename, "r"); // Open in read mode
    char buffer[MAX_LINE];

    if (file == NULL) {
        perror("Error opening file for reading");
        exit(EXIT_FAILURE);
    }

    printf("Reading contents of '%s':\n", filename);
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer);
    }
    fclose(file);
}

// Function to clear the content of a file
void clearFile(const char *filename) {
    FILE *file = fopen(filename, "w"); // Open in write mode to clear file content

    if (file == NULL) {
        perror("Error opening file for clearing");
        exit(EXIT_FAILURE);
    }

    fclose(file); // Closing the file immediately clears its content
}

// Function to count the number of lines in a file
int countLinesInFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    char buffer[MAX_LINE];
    int lineCount = 0;

    if (file == NULL) {
        perror("Error opening file for counting lines");
        exit(EXIT_FAILURE);
    }

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        lineCount++;
    }
    fclose(file);

    return lineCount;
}

// Function to replace a string in a file
void replaceInFile(const char *filename, const char *oldStr, const char *newStr) {
    FILE *file = fopen(filename, "r");
    FILE *tempFile = fopen("temp.txt", "w");
    char buffer[MAX_LINE];

    if (file == NULL || tempFile == NULL) {
        perror("Error opening file for replacement");
        exit(EXIT_FAILURE);
    }

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        char *pos = strstr(buffer, oldStr);

        if (pos != NULL) {
            // Found the string to replace
            *pos = '\0'; // Terminate the string at the position of the old string
            fprintf(tempFile, "%s%s%s", buffer, newStr, pos + strlen(oldStr));
        } else {
            fprintf(tempFile, "%s", buffer); // No replacement needed
        }
    }

    fclose(file);
    fclose(tempFile);

    // Replace the original file with the temp file
    remove(filename);
    rename("temp.txt", filename);
}

// Main function to demonstrate file handling
int main() {
    const char *filename = "example.txt";
    printf("File Handling Example Program\n");
    printf("==============================\n");

    // Clear the file content
    clearFile(filename);
    printf("Cleared content of the file: %s\n", filename);

    // Write to the file
    writeToFile(filename, "This is line 1.");
    writeToFile(filename, "This is line 2.");
    writeToFile(filename, "This is line 3.");
    printf("Wrote initial lines to the file.\n");

    // Read from the file
    readFromFile(filename);

    // Count lines in the file
    int lineCount = countLinesInFile(filename);
    printf("Total lines in the file: %d\n", lineCount);

    // Replace a string in the file
    printf("Replacing 'line 2' with 'the second line'.\n");
    replaceInFile(filename, "line 2", "the second line");
    
    // Read from the file again to see the change
    readFromFile(filename);

    return EXIT_SUCCESS;
}