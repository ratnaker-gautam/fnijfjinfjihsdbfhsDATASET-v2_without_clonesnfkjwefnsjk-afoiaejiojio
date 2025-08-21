//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to extract metadata from a given file
void extract_metadata(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    char* author = NULL;
    char* title = NULL;
    char* date = NULL;

    // Read the first line of the file, which contains the author
    if (fgets(line, MAX_LINE_LENGTH, file) == NULL) {
        printf("Error: File %s is empty\n", filename);
        exit(1);
    }

    author = strtok(line, " \t\r\n");

    // Read the second line of the file, which contains the title
    if (fgets(line, MAX_LINE_LENGTH, file) == NULL) {
        printf("Error: File %s is empty\n", filename);
        exit(1);
    }

    title = strtok(line, " \t\r\n");

    // Read the third line of the file, which contains the date
    if (fgets(line, MAX_LINE_LENGTH, file) == NULL) {
        printf("Error: File %s is empty\n", filename);
        exit(1);
    }

    date = strtok(line, " \t\r\n");

    // Print the extracted metadata
    printf("Author: %s\n", author);
    printf("Title: %s\n", title);
    printf("Date: %s\n", date);

    // Close the file
    fclose(file);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    extract_metadata(argv[1]);
    return 0;
}