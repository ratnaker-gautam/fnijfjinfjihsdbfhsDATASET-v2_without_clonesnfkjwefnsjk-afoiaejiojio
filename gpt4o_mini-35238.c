//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void countWordsLinesChars(const char *filename, long *wordCount, long *lineCount, long *charCount) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Mystical portal could not be opened: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    int inWord = 0;
    char c;
    *wordCount = *lineCount = *charCount = 0;

    while ((c = fgetc(file)) != EOF) {
        (*charCount)++;
        
        if (c == '\n') {
            (*lineCount)++;
        }

        if (isspace(c)) {
            if (inWord) {
                inWord = 0;
            }
        } else {
            if (!inWord) {
                inWord = 1;
                (*wordCount)++;
            }
        }
    }

    fclose(file);
}

void printResults(const char *filename, long wordCount, long lineCount, long charCount) {
    printf("*****************************************\n");
    printf("✨ Word Count Tool - An Enchanted Journey ✨\n");
    printf("File: %s\n", filename);
    printf("Words: %ld\n", wordCount);
    printf("Lines: %ld\n", lineCount);
    printf("Characters: %ld\n", charCount);
    printf("*****************************************\n");
}

void displayUsage() {
    printf("🌟 How to Use the Magical Word Count Tool 🌟\n");
    printf("✨ ./wordcount <filename>\n");
    printf("✨ It will unveil the secrets of count!\n");
    printf("*****************************************\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        displayUsage();
        return EXIT_FAILURE;
    }

    long wordCount, lineCount, charCount;
    countWordsLinesChars(argv[1], &wordCount, &lineCount, &charCount);
    printResults(argv[1], wordCount, lineCount, charCount);

    return EXIT_SUCCESS;
}