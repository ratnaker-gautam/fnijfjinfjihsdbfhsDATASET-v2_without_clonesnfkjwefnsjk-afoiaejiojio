//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_SIZE 1000000
#define MAX_WORDS 10000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;
    return strcmp(wc1->word, wc2->word);
}

int main(int argc, char *argv[]) {
    FILE *logFile = fopen("logfile.txt", "r");
    char logLine[MAX_LOG_SIZE];
    char word[MAX_WORD_LEN];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    if (logFile == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    while (fgets(logLine, MAX_LOG_SIZE, logFile)!= NULL) {
        char *token = strtok(logLine, " \t\n\r");
        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Too many words in log file.\n");
                return 1;
            }
            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;
            token = strtok(NULL, " \t\n\r");
        }
    }

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(logFile);
    return 0;
}