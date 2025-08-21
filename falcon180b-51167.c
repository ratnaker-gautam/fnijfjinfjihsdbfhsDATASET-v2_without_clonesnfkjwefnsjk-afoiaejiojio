//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    char line[MAX_LINE_LENGTH];
    int lineNumber;
} Line;

void readFile(FILE* file, Line* lines, int* numLines) {
    char line[MAX_LINE_LENGTH];
    int lineNumber = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        lines[lineNumber].lineNumber = lineNumber;
        strcpy(lines[lineNumber].line, line);
        lineNumber++;
        if (lineNumber >= MAX_LINES) {
            break;
        }
    }

    *numLines = lineNumber;
}

void tokenize(char* line, char* tokens[], int maxTokens) {
    int numTokens = 0;
    char* token = strtok(line, " \t\r\n");

    while (token!= NULL && numTokens < maxTokens) {
        tokens[numTokens] = token;
        numTokens++;
        token = strtok(NULL, " \t\r\n");
    }
}

void countWords(char* line, WordCount* wordCounts, int maxWordCounts) {
    char* token;
    int numTokens = 0;

    token = strtok(line, " \t\r\n");
    while (token!= NULL && numTokens < maxWordCounts) {
        if (strlen(token) > 0) {
            for (int i = 0; i < numTokens; i++) {
                if (strcmp(wordCounts[i].word, token) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }
        }
        if (strlen(token) > 0 && numTokens < maxWordCounts) {
            strcpy(wordCounts[numTokens].word, token);
            wordCounts[numTokens].count = 1;
            numTokens++;
        }
        token = strtok(NULL, " \t\r\n");
    }
}

void printWordCounts(WordCount* wordCounts, int numWordCounts) {
    for (int i = 0; i < numWordCounts; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    Line lines[MAX_LINES];
    int numLines;
    readFile(file, lines, &numLines);

    WordCount wordCounts[MAX_WORD_LENGTH];
    int numWordCounts = 0;

    for (int i = 0; i < numLines; i++) {
        char* line = lines[i].line;
        char tokens[MAX_LINE_LENGTH];
        int numTokens;

        countWords(line, wordCounts, MAX_WORD_LENGTH);
    }

    printWordCounts(wordCounts, numWordCounts);

    fclose(file);
    return 0;
}