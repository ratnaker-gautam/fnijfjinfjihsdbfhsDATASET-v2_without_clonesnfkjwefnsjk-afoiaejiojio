//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void countWordsInFile(FILE *file, long *lineCount, long *wordCount, long *charCount) {
    char ch;
    int inWord = 0;

    while ((ch = fgetc(file)) != EOF) {
        (*charCount)++;
        if (ch == '\n') {
            (*lineCount)++;
        }
        if (isspace(ch)) {
            if (inWord) {
                inWord = 0;
                (*wordCount)++;
            }
        } else {
            inWord = 1;
        }
    }
    if (inWord) {
        (*wordCount)++; // If the file ends with a word, count it.
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Oops! Looks like you forgot to provide a file name.\n");
        printf("Usage: %s <filename>\n", argv[0]);
        return 1; // Exit with an error code
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1; // Exit with an error code
    }

    long lineCount = 0, wordCount = 0, charCount = 0;

    countWordsInFile(file, &lineCount, &wordCount, &charCount);
    fclose(file);

    printf("Here's what I found in your file '%s':\n", argv[1]);
    printf("Total Lines: %ld\n", lineCount);
    printf("Total Words: %ld\n", wordCount);
    printf("Total Characters: %ld\n", charCount);

    return 0; // Exit successfully
}