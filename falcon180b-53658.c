//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = (const WordFrequency*)a;
    const WordFrequency* wordB = (const WordFrequency*)b;
    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(WordFrequency* frequencies, int numWords) {
    qsort(frequencies, numWords, sizeof(frequencies[0]), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", frequencies[i].word, frequencies[i].count);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    WordFrequency frequencies[MAX_WORDS];
    int numWords = 0;

    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char* token = strtok(input, ",.?!;:");
        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Too many unique words.\n");
                exit(1);
            }
            int wordLength = strlen(token);
            if (wordLength >= MAX_WORD_LENGTH) {
                printf("Error: Word too long.\n");
                exit(1);
            }
            strcpy(frequencies[numWords].word, token);
            frequencies[numWords].count = 1;
            numWords++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    printWordFrequencies(frequencies, numWords);
    return 0;
}