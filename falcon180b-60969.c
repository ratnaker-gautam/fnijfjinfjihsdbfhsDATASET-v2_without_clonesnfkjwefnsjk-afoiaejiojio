//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 10000

int countWords(char* line) {
    int wordCount = 0;
    int inWord = 0;
    for (int i = 0; i < strlen(line); i++) {
        if (isspace(line[i])) {
            inWord = 0;
        } else if (!inWord) {
            inWord = 1;
            wordCount++;
        }
    }
    return wordCount;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }
    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }
    char line[MAX_LINE_LENGTH];
    int lineNumber = 0;
    int totalWords = 0;
    int maxWordsPerLine = 0;
    int minWordsPerLine = 1000;
    int avgWordsPerLine = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int wordsInLine = countWords(line);
        if (wordsInLine > maxWordsPerLine) {
            maxWordsPerLine = wordsInLine;
        }
        if (wordsInLine < minWordsPerLine) {
            minWordsPerLine = wordsInLine;
        }
        totalWords += wordsInLine;
        lineNumber++;
    }
    avgWordsPerLine = totalWords / lineNumber;
    printf("Total words: %d\n", totalWords);
    printf("Average words per line: %d\n", avgWordsPerLine);
    printf("Max words per line: %d\n", maxWordsPerLine);
    printf("Min words per line: %d\n", minWordsPerLine);
    return 0;
}