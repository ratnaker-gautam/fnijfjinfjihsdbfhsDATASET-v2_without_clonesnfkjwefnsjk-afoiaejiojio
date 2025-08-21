//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_NUM_WORDS 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    if (wordA->count > wordB->count) {
        return -1;
    } else if (wordA->count < wordB->count) {
        return 1;
    } else {
        return 0;
    }
}

int main(int argc, char **argv) {
    FILE *logFile;
    char line[MAX_LINE_LENGTH];
    char *token;
    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;

    if (argc!= 2) {
        printf("Usage: %s <logfile>\n", argv[0]);
        return 1;
    }

    logFile = fopen(argv[1], "r");
    if (logFile == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, logFile)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            if (numWords >= MAX_NUM_WORDS) {
                printf("Error: Too many words in log file.\n");
                fclose(logFile);
                return 1;
            }

            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;

            token = strtok(NULL, " ");
        }
    }

    fclose(logFile);

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Word Count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%-20s %d\n", words[i].word, words[i].count);
    }

    return 0;
}