//Falcon-180B DATASET v1.0 Category: File handling ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordA = (const WordCount*)a;
    const WordCount* wordB = (const WordCount*)b;

    return strcmp(wordA->word, wordB->word);
}

void printWordCounts(WordCount* wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, inputFile)!= NULL) {
        int numWords = 0;
        WordCount wordCounts[MAX_LINE_LENGTH/MAX_WORD_LENGTH];

        char* wordStart = line;
        while ((wordStart = strtok(wordStart, " \t\n\r\f\v"))!= NULL) {
            if (numWords >= MAX_LINE_LENGTH/MAX_WORD_LENGTH) {
                break;
            }

            strcpy(wordCounts[numWords].word, wordStart);
            wordCounts[numWords].count++;
            numWords++;
        }

        printWordCounts(wordCounts, numWords);
    }

    fclose(inputFile);

    return 0;
}