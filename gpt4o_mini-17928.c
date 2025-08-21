//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void countFileContent(const char *filename, int *wordCount, int *lineCount, int *charCount) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        return;
    }

    char ch;
    int inWord = 0;

    while ((ch = fgetc(file)) != EOF) {
        (*charCount)++;
        if (ch == '\n') {
            (*lineCount)++;
        }

        if (isspace(ch)) {
            if (inWord) {
                inWord = 0; // end of a word
                (*wordCount)++;
            }
        } else {
            inWord = 1; // inside a word
        }
    }
    
    // Handle the last word if the file does not end with whitespace
    if (inWord) {
        (*wordCount)++;
    }

    fclose(file);
}

void displayCounts(const char *filename, int wordCount, int lineCount, int charCount) {
    printf("File: %s\n", filename);
    printf("Word Count: %d\n", wordCount);
    printf("Line Count: %d\n", lineCount);
    printf("Character Count: %d\n", charCount);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    int wordCount = 0, lineCount = 0, charCount = 0;

    countFileContent(filename, &wordCount, &lineCount, &charCount);
    displayCounts(filename, wordCount, lineCount, charCount);

    return EXIT_SUCCESS;
}