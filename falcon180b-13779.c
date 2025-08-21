//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_FILE_SIZE 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initializeWordCounts(WordCount* wordCounts) {
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        wordCounts[i].count = 0;
    }
}

bool isValidWord(char* word) {
    if (strlen(word) == 0) {
        return false;
    }
    for (int i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
            return false;
        }
    }
    return true;
}

void countWords(char* line, WordCount* wordCounts) {
    char word[MAX_WORD_LENGTH];
    int wordLength = 0;
    bool inWord = false;
    for (int i = 0; i < strlen(line); i++) {
        if (isalpha(line[i])) {
            if (!inWord) {
                inWord = true;
                strncpy(word, &line[i], MAX_WORD_LENGTH - 1);
                word[MAX_WORD_LENGTH - 1] = '\0';
                wordCounts[wordLength].count++;
                wordLength++;
            } else {
                strncat(word, &line[i], MAX_WORD_LENGTH - strlen(word) - 1);
                word[MAX_WORD_LENGTH - 1] = '\0';
            }
        } else {
            inWord = false;
        }
    }
}

void readFile(char* filename, WordCount* wordCounts) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }
    char line[MAX_LINE_LENGTH];
    int lineNumber = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        lineNumber++;
        if (lineNumber % 100000 == 0) {
            printf("Processing line %d...\n", lineNumber);
        }
        countWords(line, wordCounts);
    }
    fclose(file);
}

void printWordCounts(WordCount* wordCounts) {
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main(int argc, char** argv) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    WordCount wordCounts[MAX_WORD_LENGTH];
    initializeWordCounts(wordCounts);
    readFile(argv[1], wordCounts);
    printWordCounts(wordCounts);
    return 0;
}