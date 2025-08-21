//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void printHeader() {
    printf("=======================================\n");
    printf("         WORD COUNT TOOL              \n");
    printf("=======================================\n");
}

void printFooter() {
    printf("=======================================\n");
    printf("       Thank you for using!           \n");
    printf("=======================================\n");
}

void countWordsLinesChars(FILE *file, long *wordCount, long *lineCount, long *charCount) {
    int ch, lastChar = ' ';
    *wordCount = *lineCount = *charCount = 0;

    while ((ch = fgetc(file)) != EOF) {
        (*charCount)++;
        if (ch == '\n') {
            (*lineCount)++;
        }
        if (isspace(ch) && !isspace(lastChar)) {
            (*wordCount)++;
        }
        lastChar = ch;
    }
    
    if (lastChar != ' ' && lastChar != '\n') {
        (*wordCount)++;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    long wordCount, lineCount, charCount;
    countWordsLinesChars(file, &wordCount, &lineCount, &charCount);

    fclose(file);

    printHeader();
    printf("Total words: %ld\n", wordCount);
    printf("Total lines: %ld\n", lineCount);
    printf("Total characters: %ld\n", charCount);
    printFooter();

    return 0;
}