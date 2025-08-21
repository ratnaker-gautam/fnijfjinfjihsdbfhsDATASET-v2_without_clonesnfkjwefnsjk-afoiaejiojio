//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function prototypes
int countWords(const char *line);
bool isSeparator(char c);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    int totalWords = 0;
    int lineCount = 0;

    while (fgets(line, sizeof(line), file)) {
        lineCount++;
        totalWords += countWords(line);
    }

    fclose(file);

    printf("File: %s\n", argv[1]);
    printf("Total Lines: %d\n", lineCount);
    printf("Total Words: %d\n", totalWords);

    return EXIT_SUCCESS;
}

// Function to count words in a given line
int countWords(const char *line) {
    int count = 0;
    bool inWord = false;

    for (int i = 0; line[i] != '\0'; i++) {
        if (isSeparator(line[i])) {
            if (inWord) {
                inWord = false;
            }
        } else {
            if (!inWord) {
                inWord = true; // Detected the beginning of a word
                count++;
            }
        }
    }
    
    return count;
}

// Function to determine if a character is a word separator
bool isSeparator(char c) {
    return isspace(c) || c == ',' || c == '.' || c == ';' || c == '!' || c == '?' || c == '\n';
}