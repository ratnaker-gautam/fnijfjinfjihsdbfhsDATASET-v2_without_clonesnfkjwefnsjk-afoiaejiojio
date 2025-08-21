//Falcon-180B DATASET v1.0 Category: Text processing ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char *word;
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;

    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }
}

int main() {
    FILE *inputFile;
    char inputBuffer[1024];
    char *token;
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(inputBuffer, sizeof(inputBuffer), inputFile)!= NULL) {
        token = strtok(inputBuffer, ",.!?;:");

        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words exceeded.\n");
                return 1;
            }

            int wordLength = strlen(token);

            if (wordLength > MAX_WORD_LENGTH) {
                printf("Word is too long: %s\n", token);
                return 1;
            }

            WordFrequency *word = &wordFrequencies[numWords];
            strcpy(word->word, token);
            word->count = 1;

            numWords++;

            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(inputFile);

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}