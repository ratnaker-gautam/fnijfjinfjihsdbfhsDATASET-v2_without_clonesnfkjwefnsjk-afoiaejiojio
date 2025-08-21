//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: configurable
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_SIZE 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char *word;
    int count;
} WordCount;

void readLogFile(FILE *logFile, WordCount *wordCounts) {
    char line[MAX_SIZE];
    char word[MAX_WORD_LENGTH];
    int i = 0;

    while (fgets(line, MAX_SIZE, logFile)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            strncpy(word, token, MAX_WORD_LENGTH);
            word[MAX_WORD_LENGTH - 1] = '\0';

            WordCount *wordCount = NULL;
            for (int j = 0; j < i; j++) {
                if (strcmp(wordCounts[j].word, word) == 0) {
                    wordCount = &wordCounts[j];
                    break;
                }
            }

            if (wordCount == NULL) {
                wordCount = (WordCount *)malloc(sizeof(WordCount));
                strcpy(wordCount->word, word);
                wordCount->count = 1;
                wordCounts = (WordCount *)realloc(wordCounts, sizeof(WordCount) * (i + 1));
                wordCounts[i] = *wordCount;
                i++;
            } else {
                wordCount->count++;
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
        printf("Error opening log file.\n");
        exit(1);
    }

    WordCount *wordCounts = NULL;

    readLogFile(logFile, &wordCounts);

    fclose(logFile);

    int numWords = sizeof(wordCounts) / sizeof(wordCounts[0]);

    printf("Word Counts:\n");
    printWordCounts(wordCounts, numWords);

    free(wordCounts);

    return 0;
}