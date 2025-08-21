//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_FILENAME 100

void countWordsLinesChars(FILE *file, long *wordCount, long *lineCount, long *charCount) {
    char ch;
    int inWord = 0;

    *wordCount = 0;
    *lineCount = 0;
    *charCount = 0;

    while ((ch = fgetc(file)) != EOF) {
        (*charCount)++;
        
        if (ch == '\n') {
            (*lineCount)++;
        }
        
        if (isspace(ch)) {
            if (inWord) {
                inWord = 0; // End of a word
                (*wordCount)++;
            }
        } else {
            inWord = 1; // Inside a word
        }
    }

    // If the last character is not a whitespace, count the last word
    if (inWord) {
        (*wordCount)++;
    }
}

void printUsage(const char *progName) {
    printf("Usage: %s <filename>\n", progName);
    printf("Counts words, lines, and characters in the specified file.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printUsage(argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    long wordCount, lineCount, charCount;
    countWordsLinesChars(file, &wordCount, &lineCount, &charCount);
    
    fclose(file);

    printf("File: %s\n", argv[1]);
    printf("Lines: %ld\n", lineCount);
    printf("Words: %ld\n", wordCount);
    printf("Characters: %ld\n", charCount);

    return EXIT_SUCCESS;
}