//Falcon-180B DATASET v1.0 Category: Text processing ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wordA = (const WordCount *)a;
    const WordCount *wordB = (const WordCount *)b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *inputFile;
    char inputBuffer[MAX_SENTENCE_LENGTH];
    char wordBuffer[MAX_WORD_LENGTH];
    WordCount wordCounts[1000];
    int numWords = 0;
    int i;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    while (fgets(inputBuffer, MAX_SENTENCE_LENGTH, inputFile)!= NULL) {
        numWords = 0;
        strcpy(wordBuffer, "");
        for (i = 0; i < strlen(inputBuffer); i++) {
            if (isspace(inputBuffer[i])) {
                if (strlen(wordBuffer) > 0) {
                    strcpy(wordCounts[numWords].word, wordBuffer);
                    wordCounts[numWords].count = 1;
                    numWords++;
                }
                strcpy(wordBuffer, "");
            } else {
                strncat(wordBuffer, &inputBuffer[i], 1);
            }
        }
        if (strlen(wordBuffer) > 0) {
            strcpy(wordCounts[numWords].word, wordBuffer);
            wordCounts[numWords].count = 1;
            numWords++;
        }

        qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

        for (i = 0; i < numWords; i++) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
        printf("\n");
    }

    fclose(inputFile);
    return 0;
}