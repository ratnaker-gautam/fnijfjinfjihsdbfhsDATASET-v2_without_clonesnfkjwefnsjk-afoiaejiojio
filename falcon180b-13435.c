//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: imaginative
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

int compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;

    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE *logFile;
    char logLine[MAX_LOG_LINES];
    WordCount words[MAX_WORD_LENGTH];
    int numWords = 0;
    int i, j;

    logFile = fopen("logfile.txt", "r");

    if (logFile == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    while (fgets(logLine, MAX_LOG_LINES, logFile)!= NULL) {
        char *word = strtok(logLine, " \t\n\r\f\v");

        while (word!= NULL) {
            numWords++;

            if (numWords > MAX_WORD_LENGTH) {
                printf("Error: Too many words in log file.\n");
                exit(1);
            }

            strcpy(words[numWords - 1].word, word);
            words[numWords - 1].count = 1;

            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    qsort(words, numWords, sizeof(WordCount), compareWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(logFile);

    return 0;
}