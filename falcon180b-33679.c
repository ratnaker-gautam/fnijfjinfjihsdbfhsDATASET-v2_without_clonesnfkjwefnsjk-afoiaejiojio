//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 256

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_LINE_LENGTH];
    int numWords = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            strcpy(word, token);
            if (numWords >= MAX_LINE_LENGTH) {
                printf("Error: Too many words in line.\n");
                return 1;
            }
            wordCounts[numWords].word = strdup(word);
            wordCounts[numWords].count = 1;
            numWords++;
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    printWordCounts(wordCounts, numWords);

    for (int i = 0; i < numWords; i++) {
        free(wordCounts[i].word);
    }

    fclose(file);
    return 0;
}