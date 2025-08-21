//MISTRAL-7B DATASET v1.0 Category: System administration ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 256
#define BUFFER_SIZE 1024

// Function to compare two strings for qsort
int compareStrings(const void *str1, const void *str2) {
    return strcmp(*(const char **)str1, *(const char **)str2);
}

int main(int argc, char *argv[]) {
    // Check if the correct number of arguments is provided
    if (argc != 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    FILE *inputFile = fopen(argv[1], "r");
    if (!inputFile) {
        perror("Error opening input file");
        return 1;
    }

    size_t fileSize = 0;
    char buffer[BUFFER_SIZE];

    // Read the file into a buffer
    while (fgets(buffer, BUFFER_SIZE, inputFile)) {
        fileSize += strlen(buffer) + 1;
    }
    rewind(inputFile);

    // Allocate memory for the lines and the copy of lines array
    char **lines = malloc(fileSize / (MAX_LINE_LENGTH + 1) * sizeof(char *));
    char *linesCopy = malloc(fileSize * sizeof(char));

    int index = 0;
    // Read the lines into the lines array and copy them to linesCopy
    while (fgets(buffer, BUFFER_SIZE, inputFile)) {
        lines[index] = malloc(strlen(buffer) + 1);
        strcpy(lines[index], buffer);
        strcpy(linesCopy + index * (MAX_LINE_LENGTH + 1), buffer);
        index++;
    }
    fclose(inputFile);

    // Sort the linesCopy array using qsort
    qsort(linesCopy, index, sizeof(char), compareStrings);

    // Remove duplicates from lines array
    int uniqueIndex = 0;
    for (int i = 1; i < index; i++) {
        if (strcmp(lines[i], lines[uniqueIndex]) != 0) {
            uniqueIndex++;
            lines[uniqueIndex] = lines[i];
        }
    }

    // Decrease the size of lines array and linesCopy
    lines = realloc(lines, (uniqueIndex + 1) * sizeof(char *));
    linesCopy = realloc(linesCopy, (uniqueIndex + 1) * (MAX_LINE_LENGTH + 1));

    // Write the unique lines to output file
    FILE *outputFile = fopen(argv[2], "w");
    if (!outputFile) {
        perror("Error opening output file");
        free(lines);
        free(linesCopy);
        return 1;
    }

    for (int i = 0; i <= uniqueIndex; i++) {
        fprintf(outputFile, "%s", lines[i]);
    }
    fclose(outputFile);

    // Free the allocated memory
    for (int i = 0; i <= uniqueIndex; i++) {
        free(lines[i]);
    }
    free(lines);
    free(linesCopy);

    printf("Unique lines written to %s\n", argv[2]);

    return 0;
}