//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_LOG_SIZE 1000000
#define MAX_WORD_LENGTH 50
#define MIN_WORD_LENGTH 3

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void readLogFile(FILE *logFile, WordCount *wordCounts, int numWords) {
    char line[MAX_LOG_SIZE];
    int i, j;

    while (fgets(line, MAX_LOG_SIZE, logFile)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                for (j = 0; j < numWords; j++) {
                    if (strcmp(line + i, wordCounts[j].word) == 0) {
                        wordCounts[j].count++;
                        break;
                    }
                }
                if (j == numWords) {
                    strcpy(wordCounts[numWords - 1].word, line + i);
                    wordCounts[numWords - 1].count = 1;
                    numWords++;
                    break;
                }
            }
        }
    }
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    int i;

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *logFile;
    WordCount wordCounts[10];
    int numWords = 0;

    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    logFile = fopen(argv[1], "r");

    if (logFile == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    strcpy(wordCounts[numWords].word, "love");
    numWords++;
    strcpy(wordCounts[numWords].word, "romance");
    numWords++;
    strcpy(wordCounts[numWords].word, "passion");
    numWords++;

    readLogFile(logFile, wordCounts, numWords);

    fclose(logFile);

    printWordCounts(wordCounts, numWords);

    return 0;
}