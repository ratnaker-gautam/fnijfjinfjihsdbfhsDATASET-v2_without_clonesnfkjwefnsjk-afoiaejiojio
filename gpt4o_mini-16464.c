//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function prototype
int countWordsInLine(char *line, int startIndex);
bool isWordChar(char c);

// Recursive function to count words in a line
int countWordsInLine(char *line, int startIndex) {
    // Base case: if we reach the end of the line, return 0
    if (line[startIndex] == '\0') {
        return 0;
    }

    // Skip non-word characters
    while (line[startIndex] != '\0' && !isWordChar(line[startIndex])) {
        startIndex++;
    }

    // If we have reached the end of the line, return 0
    if (line[startIndex] == '\0') {
        return 0;
    }

    // Count this word and call recursively for remaining characters in the line
    return 1 + countWordsInLine(line, startIndex + 1);
}

// Helper function to identify if a character is part of a word
bool isWordChar(char c) {
    return isalpha(c) || c == '\'' || c == '-'; // Expanding characters that are considered in words
}

// Function to read the file and count words
int countWordsInFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    int totalWords = 0;

    // Read each line from the file
    while (fgets(line, sizeof(line), file)) {
        totalWords += countWordsInLine(line, 0); // Start counting from index 0
    }

    fclose(file);
    return totalWords;
}

// Main function
int main(int argc, char *argv[]) {
    // Check for the correct number of arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    int totalWordCount = countWordsInFile(filename);

    if (totalWordCount >= 0) {
        printf("Total words in file '%s': %d\n", filename, totalWordCount);
    } else {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}