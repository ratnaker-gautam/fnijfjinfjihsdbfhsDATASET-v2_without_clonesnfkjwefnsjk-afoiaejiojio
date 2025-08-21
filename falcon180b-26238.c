//Falcon-180B DATASET v1.0 Category: Text processing ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *inputFile;
    char inputBuffer[MAX_WORD_LENGTH];
    char *token;
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    int i;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Read input file and count words
    while (fgets(inputBuffer, MAX_WORD_LENGTH, inputFile)!= NULL) {
        token = strtok(inputBuffer, " \t\n\r\f\v");
        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Maximum number of words exceeded.\n");
                fclose(inputFile);
                return 1;
            }
            strcpy(wordCounts[numWords].word, token);
            wordCounts[numWords].count = 1;
            numWords++;
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }
    fclose(inputFile);

    // Sort words alphabetically
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    // Print word counts
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}