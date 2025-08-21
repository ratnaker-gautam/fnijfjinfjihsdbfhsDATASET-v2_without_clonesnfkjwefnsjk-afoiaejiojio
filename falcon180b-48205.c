//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void readLog(FILE* logFile, WordCount* wordCounts) {
    char line[MAX_LOG_SIZE];
    while (fgets(line, MAX_LOG_SIZE, logFile)!= NULL) {
        char* token = strtok(line, " ");
        while (token!= NULL) {
            int i;
            for (i = 0; i < MAX_WORD_LENGTH - 1 && token[i]!= '\0'; i++) {
                wordCounts[i].word[i] = token[i];
            }
            wordCounts[i].word[i] = '\0';
            wordCounts[i].count++;
            token = strtok(NULL, " ");
        }
    }
}

void printWordCounts(WordCount* wordCounts) {
    int i;
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main() {
    FILE* logFile = fopen("logfile.txt", "r");
    if (logFile == NULL) {
        printf("Error: could not open log file.\n");
        return 1;
    }

    WordCount wordCounts[MAX_WORD_LENGTH];
    memset(wordCounts, 0, sizeof(wordCounts));

    readLog(logFile, wordCounts);
    fclose(logFile);

    printWordCounts(wordCounts);

    return 0;
}