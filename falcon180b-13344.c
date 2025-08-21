//Falcon-180B DATASET v1.0 Category: Text processing ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    return strcmp(wordA->word, wordB->word);
}

void countWords(char *line, WordCount *wordCounts, int numWords) {
    char *word = strtok(line, " \t\r\n\f\v");
    while (word!= NULL) {
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(word, wordCounts[i].word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }
        if (i == numWords) {
            if (numWords == MAX_WORD_LENGTH) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }
            strncpy(wordCounts[numWords].word, word, MAX_WORD_LENGTH - 1);
            wordCounts[numWords].word[MAX_WORD_LENGTH - 1] = '\0';
            wordCounts[numWords].count = 1;
            numWords++;
        }
        word = strtok(NULL, " \t\r\n\f\v");
    }
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%-20s %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *inputFile;
    char line[MAX_LINE_LENGTH];
    WordCount wordCounts[MAX_WORD_LENGTH];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, inputFile)!= NULL) {
        countWords(line, wordCounts, numWords);
    }

    fclose(inputFile);

    printWordCounts(wordCounts, numWords);

    return 0;
}