//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = a;
    const WordFrequency *wordB = b;
    return strcmp(wordA->word, wordB->word);
}

void printWordFrequency(WordFrequency *wordFrequency, int numWords) {
    qsort(wordFrequency, numWords, sizeof(WordFrequency), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequency[i].word, wordFrequency[i].count);
    }
}

int main() {
    FILE *inputFile;
    char inputBuffer[MAX_WORD_LENGTH];
    char *token;
    WordFrequency wordFrequency[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(inputBuffer, MAX_WORD_LENGTH, inputFile)!= NULL) {
        token = strtok(inputBuffer, ",.!?;:\"'");
        while (token!= NULL) {
            int wordLength = strlen(token);
            if (wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
                strcpy(wordFrequency[numWords].word, token);
                wordFrequency[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(inputFile);

    printWordFrequency(wordFrequency, numWords);

    return 0;
}