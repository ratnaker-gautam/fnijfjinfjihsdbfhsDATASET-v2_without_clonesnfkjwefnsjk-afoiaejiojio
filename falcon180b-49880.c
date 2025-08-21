//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define MAX_WORD_COUNT 1000

typedef struct {
    char *word;
    int count;
} WordCount;

void countWords(char *line, WordCount *wordCounts, int numWordCounts) {
    char *word = strtok(line, ",.!?;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < numWordCounts; i++) {
            if (strcmp(word, wordCounts[i].word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }
        if (i == numWordCounts) {
            if (numWordCounts >= MAX_WORD_COUNT) {
                printf("Error: Maximum word count exceeded\n");
                exit(1);
            }
            wordCounts[numWordCounts].word = strdup(word);
            wordCounts[numWordCounts].count = 1;
            numWordCounts++;
        }
        word = strtok(NULL, ",.!?;:");
    }
}

void printWordCounts(WordCount *wordCounts, int numWordCounts) {
    printf("Word Counts:\n");
    for (int i = 0; i < numWordCounts; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *inputFile;
    char line[MAX_LINE_LENGTH];
    WordCount wordCounts[MAX_WORD_COUNT];
    int numWordCounts = 0;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, inputFile)!= NULL) {
        countWords(line, wordCounts, numWordCounts);
    }

    fclose(inputFile);

    printWordCounts(wordCounts, numWordCounts);

    return 0;
}