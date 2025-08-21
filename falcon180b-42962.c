//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 1000
#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char *word;
    int count;
} WordFrequency;

WordFrequency wordFrequencies[MAX_WORDS];
int numWords;

void initWordFrequencies() {
    numWords = 0;
}

void addWord(char *word) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(wordFrequencies[i].word, word) == 0) {
            wordFrequencies[i].count++;
            return;
        }
    }
    if (numWords >= MAX_WORDS) {
        printf("Error: Too many words\n");
        exit(1);
    }
    strncpy(wordFrequencies[numWords].word, word, MAX_WORD_LENGTH);
    wordFrequencies[numWords].count = 1;
    numWords++;
}

void printConspiracyTheory() {
    int numWordsInTheory = rand() % 20 + 5;
    char theory[MAX_WORD_LENGTH * numWordsInTheory];
    int i;
    for (i = 0; i < numWordsInTheory; i++) {
        int wordIndex = rand() % numWords;
        strncat(theory, wordFrequencies[wordIndex].word, MAX_WORD_LENGTH);
        if (i < numWordsInTheory - 1) {
            strncat(theory, " ", MAX_WORD_LENGTH);
        }
    }
    printf("Conspiracy Theory: %s\n", theory);
}

int main() {
    srand(time(NULL));
    initWordFrequencies();

    char input[MAX_WORD_LENGTH];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *word = strtok(input, ",.?!");
        while (word!= NULL) {
            addWord(word);
            word = strtok(NULL, ",.?!");
        }
    }

    int numTheories = rand() % 10 + 1;
    for (int i = 0; i < numTheories; i++) {
        printConspiracyTheory();
    }

    return 0;
}