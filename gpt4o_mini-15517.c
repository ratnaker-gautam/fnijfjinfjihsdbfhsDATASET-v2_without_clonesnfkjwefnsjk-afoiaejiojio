//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function declarations
void countWordsLinesChars(const char *filename, long *wordCount, long *lineCount, long *charCount);
bool isWhitespace(char c);
long countWordsInLine(const char *line);
void printCounts(long wordCount, long lineCount, long charCount);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    long wordCount = 0, lineCount = 0, charCount = 0;
    const char *filename = argv[1];

    countWordsLinesChars(filename, &wordCount, &lineCount, &charCount);
    printCounts(wordCount, lineCount, charCount);

    return EXIT_SUCCESS;
}

void countWordsLinesChars(const char *filename, long *wordCount, long *lineCount, long *charCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Cannot open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        (*lineCount)++;
        (*charCount) += strlen(line);
        *wordCount += countWordsInLine(line);
    }

    fclose(file);
}

bool isWhitespace(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

long countWordsInLine(const char *line) {
    long count = 0;
    bool inWord = false;

    while (*line) {
        if (!isWhitespace(*line)) {
            if (!inWord) {
                inWord = true;
                count++;
            }
        } else {
            inWord = false;
        }
        line++;
    }

    return count;
}

void printCounts(long wordCount, long lineCount, long charCount) {
    printf("Words: %ld\n", wordCount);
    printf("Lines: %ld\n", lineCount);
    printf("Characters: %ld\n", charCount);
}