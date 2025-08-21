//Falcon-180B DATASET v1.0 Category: Data mining ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_WORDS];
    int numWords;
} WordFrequencyList;

void readWords(FILE *file, WordFrequencyList *wordList) {
    char word[MAX_WORD_LENGTH];
    int numWords = 0;

    while (fscanf(file, "%s", word)!= EOF) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Maximum number of words reached.\n");
            exit(1);
        }

        int i;
        for (i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }

        int found = 0;
        for (i = 0; i < wordList->numWords; i++) {
            if (strcmp(word, wordList->words[i].word) == 0) {
                wordList->words[i].frequency++;
                found = 1;
                break;
            }
        }

        if (!found) {
            strcpy(wordList->words[wordList->numWords].word, word);
            wordList->words[wordList->numWords].frequency = 1;
            wordList->numWords++;
        }

        numWords++;
    }
}

void displayWordFrequencies(WordFrequencyList *wordList, int numWords) {
    printf("Word\tFrequency\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordList->words[i].word, wordList->words[i].frequency);
    }
}

int main() {
    FILE *file;
    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: Unable to open input file.\n");
        exit(1);
    }

    WordFrequencyList wordList;
    wordList.numWords = 0;

    readWords(file, &wordList);

    fclose(file);

    displayWordFrequencies(&wordList, wordList.numWords);

    return 0;
}