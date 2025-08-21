//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void countWordsLinesChars(FILE *file, long *wordCount, long *lineCount, long *charCount) {
    int ch;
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
            }
        } else {
            if (!inWord) {
                inWord = 1; // Start of a word
                (*wordCount)++;
            }
        }
    }
}

void displayCounts(long wordCount, long lineCount, long charCount) {
    printf("Word Count: %ld\n", wordCount);
    printf("Line Count: %ld\n", lineCount);
    printf("Character Count: %ld\n", charCount);
}

int main(int argc, char *argv[]) {
    FILE *file;
    long wordCount = 0, lineCount = 0, charCount = 0;

    if (argc < 2) {
        printf("No file provided. Reading from standard input (CTRL+D to end)...\n");
        countWordsLinesChars(stdin, &wordCount, &lineCount, &charCount);
    } else {
        for (int i = 1; i < argc; i++) {
            file = fopen(argv[i], "r");
            if (file == NULL) {
                perror("Error opening file");
                continue;
            }
            printf("Processing file: %s\n", argv[i]);
            countWordsLinesChars(file, &wordCount, &lineCount, &charCount);
            fclose(file);
        }
    }

    displayCounts(wordCount, lineCount, charCount);

    return 0;
}