//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define WORD_SIZE 10
#define MAX_WORDS 100000

typedef struct {
    char word[WORD_SIZE];
    int count;
} WordFrequency;

bool compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b) < 0;
}

void countWords(char *text) {
    char *word = strtok(text, ",.?!;:");
    WordFrequency *wordFrequencies = malloc(MAX_WORDS * sizeof(WordFrequency));
    int numWords = 0;

    while (word!= NULL) {
        bool found = false;
        for (int i = 0; i < numWords; i++) {
            if (strcmp(wordFrequencies[i].word, word) == 0) {
                wordFrequencies[i].count++;
                found = true;
                break;
            }
        }

        if (!found) {
            strncpy(wordFrequencies[numWords].word, word, WORD_SIZE);
            wordFrequencies[numWords].count = 1;
            numWords++;

            if (numWords == MAX_WORDS) {
                qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);
                break;
            }
        }

        word = strtok(NULL, ",.?!;:");
    }

    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }

    free(wordFrequencies);
}

int main() {
    char text[1000000];
    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);
    countWords(text);

    return 0;
}