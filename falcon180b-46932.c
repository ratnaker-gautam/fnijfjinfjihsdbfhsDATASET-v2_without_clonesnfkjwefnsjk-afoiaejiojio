//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_LINES 1000000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

void countWords(char* logLine, WordCount* wordCounts, int numWords) {
    char* word = strtok(logLine, " ");
    while (word!= NULL && numWords > 0) {
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(word, wordCounts[i].word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }
        if (i == numWords) {
            if (numWords >= MAX_WORD_LENGTH) {
                printf("Error: too many unique words in log file.\n");
                exit(1);
            }
            strncpy(wordCounts[numWords].word, word, MAX_WORD_LENGTH - 1);
            wordCounts[numWords].word[MAX_WORD_LENGTH - 1] = '\0';
            wordCounts[numWords].count = 1;
            numWords++;
        }
        word = strtok(NULL, " ");
    }
}

void printWordCounts(WordCount* wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
    printf("Word Counts:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE* logFile = fopen(argv[1], "r");
    if (logFile == NULL) {
        printf("Error: could not open log file.\n");
        return 1;
    }

    char logLine[1024];
    WordCount wordCounts[MAX_WORD_LENGTH];
    int numWords = 0;

    while (fgets(logLine, sizeof(logLine), logFile)!= NULL) {
        countWords(logLine, wordCounts, numWords);
    }

    fclose(logFile);
    printWordCounts(wordCounts, numWords);

    return 0;
}