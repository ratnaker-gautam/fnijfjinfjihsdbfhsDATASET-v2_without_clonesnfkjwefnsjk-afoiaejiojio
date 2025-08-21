//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    WordFrequency* wordA = (WordFrequency*)a;
    WordFrequency* wordB = (WordFrequency*)b;

    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(WordFrequency* wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }
}

int main() {
    char input[MAX_WORD_LEN];
    char* token;
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    printf("Enter text:\n");
    fgets(input, MAX_WORD_LEN, stdin);

    token = strtok(input, " ");
    while (token!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Too many words.\n");
            exit(1);
        }

        strcpy(wordFrequencies[numWords].word, token);
        wordFrequencies[numWords].count = 1;
        numWords++;

        token = strtok(NULL, " ");
    }

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}