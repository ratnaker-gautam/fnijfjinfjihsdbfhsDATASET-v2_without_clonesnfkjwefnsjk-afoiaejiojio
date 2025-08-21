//Falcon-180B DATASET v1.0 Category: Text processing ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }
}

int main() {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH * 10];
    char *token;
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Reached maximum number of words.\n");
                return 1;
            }

            strcpy(wordFrequencies[numWords].word, token);
            wordFrequencies[numWords].count = 1;
            numWords++;

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}