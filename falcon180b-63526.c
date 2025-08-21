//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 1000
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wc1 = (const WordCount*)a;
    const WordCount* wc2 = (const WordCount*)b;
    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE* logFile = fopen("logfile.txt", "r");
    if (logFile == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    char line[MAX_LINES];
    int numLines = 0;
    while (fgets(line, MAX_LINES, logFile)!= NULL) {
        numLines++;
    }

    rewind(logFile);
    char* words[MAX_LINES];
    int numWords = 0;
    int lineNum = 0;
    while (fgets(line, MAX_LINES, logFile)!= NULL) {
        char* token = strtok(line, " ");
        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Too many words in line %d.\n", lineNum+1);
                exit(1);
            }
            strcpy(words[numWords], token);
            numWords++;
            token = strtok(NULL, " ");
        }
        lineNum++;
    }

    qsort(words, numWords, sizeof(char*), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i], 1);
    }

    return 0;
}