//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

void countWordsAndLines(const char *filename, int *wordCount, int *lineCount, int *charCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    *wordCount = 0;
    *lineCount = 0;
    *charCount = 0;

    while (fgets(line, sizeof(line), file)) {
        (*lineCount)++; // Increment line count

        for (int i = 0; line[i] != '\0'; i++) {
            if (!isspace(line[i])) {
                (*charCount)++; // Increment character count for non-whitespace characters
            }
        }

        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            (*wordCount)++; // Increment word count for each token
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);
}

void displayCounts(const char *filename, int wordCount, int lineCount, int charCount) {
    printf("File: %s\n", filename);
    printf("Number of lines: %d\n", lineCount);
    printf("Number of words: %d\n", wordCount);
    printf("Number of characters (excluding spaces): %d\n", charCount);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int wordCount, lineCount, charCount;
    countWordsAndLines(argv[1], &wordCount, &lineCount, &charCount);
    displayCounts(argv[1], wordCount, lineCount, charCount);

    return EXIT_SUCCESS;
}