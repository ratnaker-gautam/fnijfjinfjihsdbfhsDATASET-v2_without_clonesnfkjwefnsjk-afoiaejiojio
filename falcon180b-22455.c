//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_LINES 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void readLogFile(FILE *logFile, WordCount *wordCounts, int numWords) {
    char line[MAX_LOG_LINES];
    while (fgets(line, MAX_LOG_LINES, logFile)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(token, wordCounts[i].word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                if (numWords < MAX_WORD_LENGTH) {
                    strcpy(wordCounts[numWords].word, token);
                    wordCounts[numWords].count = 1;
                    numWords++;
                }
            }
            token = strtok(NULL, " ");
        }
    }
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    printf("Word Counts:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE *logFile = fopen(argv[1], "r");
    if (logFile == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    int numWords = 0;
    WordCount wordCounts[MAX_WORD_LENGTH];

    char *keywords[] = {"error", "warning", "info", "debug", "trace"};
    for (int i = 0; i < sizeof(keywords)/sizeof(keywords[0]); i++) {
        strcpy(wordCounts[i].word, keywords[i]);
        wordCounts[i].count = 0;
        numWords++;
    }

    readLogFile(logFile, wordCounts, numWords);

    fclose(logFile);

    printWordCounts(wordCounts, numWords);

    return 0;
}