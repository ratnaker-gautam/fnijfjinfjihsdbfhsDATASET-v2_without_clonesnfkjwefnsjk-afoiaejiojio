//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFrequency;

void addWord(char* word, WordFrequency* freqTable, int* numWords) {
    int i;
    for (i = 0; i < *numWords; i++) {
        if (strcmp(freqTable[i].word, word) == 0) {
            freqTable[i].count++;
            return;
        }
    }
    strcpy(freqTable[*numWords].word, word);
    freqTable[*numWords].count = 1;
    (*numWords)++;
}

void printFreqTable(WordFrequency* freqTable, int numWords) {
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", freqTable[i].word, freqTable[i].count);
    }
}

int main() {
    char text[MAX_WORDS][MAX_WORD_LEN];
    int numWords = 0;
    int i, j;

    printf("Enter a text to analyze: ");
    fgets(text[numWords], MAX_WORD_LEN, stdin);
    strtok(text[numWords], " ");
    while (strtok(NULL, " ")!= NULL) {
        numWords++;
        if (numWords >= MAX_WORDS) {
            printf("Error: Text is too long.\n");
            exit(1);
        }
    }

    WordFrequency freqTable[MAX_WORDS];
    for (i = 0; i < numWords; i++) {
        freqTable[i].count = 0;
        strcpy(freqTable[i].word, text[i]);
    }

    for (i = 0; i < numWords; i++) {
        for (j = i + 1; j < numWords; j++) {
            if (strcmp(text[i], text[j]) == 0) {
                freqTable[i].count++;
                freqTable[j].count++;
            }
        }
    }

    printf("Frequency table:\n");
    printFreqTable(freqTable, numWords);

    return 0;
}