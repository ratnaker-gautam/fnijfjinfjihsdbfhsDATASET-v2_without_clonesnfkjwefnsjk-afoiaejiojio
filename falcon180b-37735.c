//Falcon-180B DATASET v1.0 Category: Data mining ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_INPUT_SIZE 1000
#define MAX_WORD_SIZE 50

typedef struct {
    char word[MAX_WORD_SIZE];
    int frequency;
} WordFrequency;

void generateRandomInput(char *input, int size) {
    srand(time(NULL));

    for (int i = 0; i < size; i++) {
        input[i] = rand() % 26 + 'a';
    }

    input[size - 1] = '\0';
}

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    char input[MAX_INPUT_SIZE];
    generateRandomInput(input, MAX_INPUT_SIZE);

    int numWords = 0;
    WordFrequency wordFrequencies[MAX_WORD_SIZE];

    char *token = strtok(input, " ");
    while (token!= NULL) {
        int index = 0;
        while (index < numWords && strcmp(wordFrequencies[index].word, token)!= 0) {
            index++;
        }

        if (index == numWords) {
            strcpy(wordFrequencies[numWords].word, token);
            numWords++;
        }

        wordFrequencies[index].frequency++;

        token = strtok(NULL, " ");
    }

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}