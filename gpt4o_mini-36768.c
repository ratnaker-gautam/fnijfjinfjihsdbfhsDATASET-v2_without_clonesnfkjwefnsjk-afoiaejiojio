//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function prototypes
void countWordsLinesChars(const char *filename, unsigned long *wordCount, unsigned long *lineCount, unsigned long *charCount);
bool isWordCharacter(char c);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    unsigned long wordCount = 0, lineCount = 0, charCount = 0;

    countWordsLinesChars(argv[1], &wordCount, &lineCount, &charCount);

    printf("File: %s\n", argv[1]);
    printf("Words: %lu\n", wordCount);
    printf("Lines: %lu\n", lineCount);
    printf("Characters: %lu\n", charCount);

    return EXIT_SUCCESS;
}

// Function to count words, lines, and characters in a given file
void countWordsLinesChars(const char *filename, unsigned long *wordCount, unsigned long *lineCount, unsigned long *charCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    bool inWord = false;

    while (fgets(line, MAX_LINE_LENGTH, file)) {
        (*lineCount)++;  // Increment line count
        (*charCount) += strlen(line);  // Update character count

        for (int i = 0; line[i] != '\0'; i++) {
            if (isWordCharacter(line[i])) {
                if (!inWord) {
                    inWord = true;  // We are inside a word
                    (*wordCount)++;  // Increment word count
                }
            } else {
                inWord = false;  // End of a word
            }
        }
    }

    fclose(file);
}

// Function to check if a character is part of a word
bool isWordCharacter(char c) {
    return isalnum(c) || c == '\'' || c == '-';  // Consider alphanumeric, apostrophes and hyphens as word characters
}