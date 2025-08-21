//Falcon-180B DATASET v1.0 Category: Educational ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>
#include <limits.h>
#include <float.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20
#define MIN_WORD_LENGTH 3

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareStrings(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int getWordFrequency(char *sentence, WordFrequency *wordFrequencies, int numWords) {
    char *word = strtok(sentence, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(wordFrequencies[i].word, word) == 0) {
                wordFrequencies[i].frequency++;
                break;
            }
        }
        if (i == numWords) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                return -1;
            }
            strncpy(wordFrequencies[numWords].word, word, MAX_WORD_LENGTH);
            wordFrequencies[numWords].frequency = 1;
            numWords++;
        }
        word = strtok(NULL, " ");
    }
    return 0;
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareStrings);
    printf("Word frequencies:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    printf("Enter a sentence:\n");
    fgets(input, MAX_WORD_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    if (getWordFrequency(input, wordFrequencies, numWords)!= 0) {
        return 1;
    }

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}