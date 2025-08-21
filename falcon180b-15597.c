//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1000000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void readLog(FILE *logFile, WordCount *wordCounts, int numWords) {
    char line[MAX_LOG_SIZE];
    char word[MAX_WORD_LEN];
    int i = 0;
    while (fgets(line, MAX_LOG_SIZE, logFile)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            strcpy(word, token);
            for (int j = 0; j < strlen(word); j++) {
                if (word[j] == '.') {
                    word[j] = '\0';
                }
            }
            for (int k = 0; k < numWords; k++) {
                if (strcmp(word, wordCounts[k].word) == 0) {
                    wordCounts[k].count++;
                    break;
                }
            }
            token = strtok(NULL, " ");
        }
    }
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *logFile;
    logFile = fopen("logfile.txt", "r");
    if (logFile == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    int numWords = 5;
    WordCount wordCounts[numWords];

    strcpy(wordCounts[0].word, "error");
    strcpy(wordCounts[1].word, "warning");
    strcpy(wordCounts[2].word, "success");
    strcpy(wordCounts[3].word, "fail");
    strcpy(wordCounts[4].word, "info");

    readLog(logFile, wordCounts, numWords);

    printWordCounts(wordCounts, numWords);

    fclose(logFile);
    return 0;
}