//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_SIZE 1000000
#define MAX_WORD_SIZE 100

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

void readLogFile(FILE *logFile, WordCount *wordCounts, int numWords) {
    char line[MAX_LOG_SIZE];
    while (fgets(line, MAX_LOG_SIZE, logFile)) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(token, wordCounts[i].word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                WordCount newWord;
                strcpy(newWord.word, token);
                newWord.count = 1;
                wordCounts = realloc(wordCounts, sizeof(WordCount) * (numWords + 1));
                memmove(wordCounts + numWords, wordCounts, sizeof(WordCount) * numWords);
                wordCounts[numWords] = newWord;
                numWords++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    printf("Word Counts:\n");
    printf("--------------------\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *logFile;
    logFile = fopen("logfile.txt", "r");
    if (logFile == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    int numWords = 0;
    WordCount *wordCounts = malloc(sizeof(WordCount));

    readLogFile(logFile, wordCounts, numWords);

    fclose(logFile);

    printWordCounts(wordCounts, numWords);

    free(wordCounts);

    return 0;
}