//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 512

// Function to count words, lines, and return average words per line
void analyzeFile(const char *filename, int *wordCount, int *lineCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    int wordsInLine;

    *wordCount = 0;
    *lineCount = 0;

    while (fgets(buffer, BUFFER_SIZE, file)) {
        (*lineCount)++; // Increment line count
        wordsInLine = 0;
        char *token = strtok(buffer, " \t\n"); // Tokenize based on space, tab, or newline
        while (token) {
            // Check if token is a valid word
            if (strlen(token) > 0 && isalpha(token[0])) {
                wordsInLine++;
                (*wordCount)++; // Increment word count for valid words
            }
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);

    // Output stats to user
    printf("Total lines: %d\n", *lineCount);
    if (*lineCount > 0) {
        printf("Total words: %d\n", *wordCount);
        printf("Average words per line: %.2f\n", (float)*wordCount / *lineCount);
    } else {
        printf("No lines found in the file.\n");
    }
}

// The main driver function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int wordCount = 0;
    int lineCount = 0;

    // Analyze the file provided as input
    analyzeFile(argv[1], &wordCount, &lineCount);

    return EXIT_SUCCESS;
}