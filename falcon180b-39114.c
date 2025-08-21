//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_SIZE 10000
#define MAX_WORD_SIZE 100

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;

    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE *logFile;
    char logBuffer[MAX_LOG_SIZE];
    char wordBuffer[MAX_WORD_SIZE];
    int wordCount = 0;
    WordCount wordList[MAX_WORD_SIZE];

    logFile = fopen("example.log", "r");

    if (logFile == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    while (fgets(logBuffer, MAX_LOG_SIZE, logFile)!= NULL) {
        char *token = strtok(logBuffer, ",.?!;:");

        while (token!= NULL) {
            strcpy(wordBuffer, token);

            for (int i = 0; i < strlen(wordBuffer); i++) {
                if (!isalpha(wordBuffer[i])) {
                    wordBuffer[i] = '\0';
                }
            }

            WordCount *word = bsearch(wordBuffer, wordList, wordCount, sizeof(WordCount), compareWords);

            if (word == NULL) {
                wordList[wordCount] = (WordCount) {
                   .word = strdup(wordBuffer),
                   .count = 1
                };
                wordCount++;
            } else {
                word->count++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(logFile);

    qsort(wordList, wordCount, sizeof(WordCount), compareWords);

    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }

    return 0;
}