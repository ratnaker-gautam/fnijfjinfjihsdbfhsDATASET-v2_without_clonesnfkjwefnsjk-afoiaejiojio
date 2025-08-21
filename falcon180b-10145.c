//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = (const WordFrequency*)a;
    const WordFrequency* wordB = (const WordFrequency*)b;

    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(WordFrequency* wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    char* token;
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    printf("Enter some text:\n");
    fgets(input, MAX_WORD_LENGTH, stdin);

    token = strtok(input, ",.?!;:");
    while (token!= NULL) {
        int wordLength = strlen(token);

        if (wordLength > MAX_WORD_LENGTH) {
            printf("Error: Word is too long.\n");
            return 1;
        }

        for (int i = 0; i < numWords; i++) {
            if (strcmp(wordFrequencies[i].word, token) == 0) {
                wordFrequencies[i].count++;
                break;
            }
        }

        if (numWords >= MAX_WORDS) {
            printf("Error: Too many unique words.\n");
            return 1;
        }

        strcpy(wordFrequencies[numWords].word, token);
        wordFrequencies[numWords].count = 1;
        numWords++;

        token = strtok(NULL, ",.?!;:");
    }

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}