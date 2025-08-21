//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_NAME 256
#define MAX_LINE_LENGTH 1024

// Global variables
FILE *inputFile, *outputFile;
char filePath[MAX_FILE_NAME];
char line[MAX_LINE_LENGTH];
int lineCounter = 0;

// Function to open a file in read mode
void openFile(char *filename) {
    inputFile = fopen(filename, "r");
    if (inputFile == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
}

// Function to open a file in write mode
void openOutputFile(char *filename) {
    outputFile = fopen(filename, "w");
    if (outputFile == NULL) {
        perror("Error opening output file");
        exit(EXIT_FAILURE);
    }
}

// Function to read a line from the input file
void readLine() {
    fgets(line, MAX_LINE_LENGTH, inputFile);
    line[strcspn(line, "\n")] = '\0'; // Remove newline character
    lineCounter++;
}

// Function to write the contents of the line to the output file
void writeLine() {
    fprintf(outputFile, "%s\n", line);
}

int main() {
    // Ask the user for the input file name
    printf("Enter the name of the input file: ");
    fgets(filePath, MAX_FILE_NAME, stdin);
    filePath[strcspn(filePath, "\n")] = '\0'; // Remove newline character

    // Open the input file
    openFile(filePath);

    // Read the contents of the input file line by line
    while (fgets(line, MAX_LINE_LENGTH, inputFile) != NULL) {
        // Write the contents of the line to the output file
        writeLine();
    }

    // Close the input file
    fclose(inputFile);

    // Ask the user for the output file name
    printf("Enter the name of the output file: ");
    fgets(filePath, MAX_FILE_NAME, stdin);
    filePath[strcspn(filePath, "\n")] = '\0'; // Remove newline character

    // Open the output file
    openOutputFile(filePath);

    // Write the contents of the line to the output file
    writeLine();

    // Close the output file
    fclose(outputFile);

    // Print the final result
    printf("The result is in %s\n", filePath);

    return 0;
}