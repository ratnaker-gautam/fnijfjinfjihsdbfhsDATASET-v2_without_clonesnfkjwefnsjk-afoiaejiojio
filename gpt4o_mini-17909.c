//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int countWords(const char *filename);
int countLines(const char *filename);
int countCharacters(const char *filename);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    
    const char *filename = argv[1];

    int wordCount = countWords(filename);
    int lineCount = countLines(filename);
    int charCount = countCharacters(filename);

    if (wordCount == -1 || lineCount == -1 || charCount == -1) {
        printf("Error reading the file: %s\n", filename);
        return 1;
    }

    printf("File: %s\n", filename);
    printf("Number of words: %d\n", wordCount);
    printf("Number of lines: %d\n", lineCount);
    printf("Number of characters: %d\n", charCount);

    return 0;
}

int countWords(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return -1;
    }

    int wordCount = 0;
    int inWord = 0;
    char ch;

    while ((ch = fgetc(file)) != EOF) {
        if (isspace(ch)) {
            if (inWord) {
                inWord = 0;
            }
        } else {
            if (!inWord) {
                inWord = 1;
                wordCount++;
            }
        }
    }

    fclose(file);
    return wordCount;
}

int countLines(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return -1;
    }

    int lineCount = 0;
    char ch;

    while ((ch = fgetc(file)) != EOF) {
        if (ch == '\n') {
            lineCount++;
        }
    }

    // Count the last line if it doesn't end with a newline
    if (ftell(file) > 0) {
        lineCount++;
    }

    fclose(file);
    return lineCount;
}

int countCharacters(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return -1;
    }

    int charCount = 0;
    char ch;

    while ((ch = fgetc(file)) != EOF) {
        charCount++;
    }

    fclose(file);
    return charCount;
}