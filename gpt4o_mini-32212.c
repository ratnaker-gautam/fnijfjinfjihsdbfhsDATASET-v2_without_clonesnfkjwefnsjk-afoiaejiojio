//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function to count words, lines, and characters
void countFileStats(FILE *file, long *wordCount, long *lineCount, long *charCount) {
    char line[MAX_LINE_LENGTH];
    int inWord = 0; // to track if we are in a word

    while (fgets(line, sizeof(line), file) != NULL) {
        (*lineCount)++; // Count the line
        (*charCount) += strlen(line); // Count the characters in the line

        for (int i = 0; line[i] != '\0'; i++) {
            if (isspace(line[i])) {
                inWord = 0; // End of a word
            } else if (inWord == 0) {
                inWord = 1; // We're in a word
                (*wordCount)++; // Count a new word
            }
        }
    }
}

// Function to display the counts
void displayCounts(const char *filename, long wordCount, long lineCount, long charCount) {
    printf("Statistics for file: %s\n", filename);
    printf("Lines: %ld\n", lineCount);
    printf("Words: %ld\n", wordCount);
    printf("Characters: %ld\n", charCount);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    long wordCount = 0, lineCount = 0, charCount = 0;
    countFileStats(file, &wordCount, &lineCount, &charCount);
    displayCounts(filename, wordCount, lineCount, charCount);

    if (fclose(file) != 0) {
        perror("Error closing file");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}