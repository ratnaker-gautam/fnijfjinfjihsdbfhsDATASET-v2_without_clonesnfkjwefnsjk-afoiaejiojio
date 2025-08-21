//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void initializeWordFrequency(WordFrequency* wordFrequency) {
    for (int i = 0; i < MAX_WORDS; i++) {
        wordFrequency[i].word[0] = '\0';
        wordFrequency[i].count = 0;
    }
}

int compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = (const WordFrequency*)a;
    const WordFrequency* wordB = (const WordFrequency*)b;

    return strcmp(wordA->word, wordB->word);
}

void updateWordFrequency(WordFrequency* wordFrequency, const char* word) {
    int index = 0;

    while (index < MAX_WORDS && wordFrequency[index].word[0]!= '\0') {
        if (strcmp(wordFrequency[index].word, word) == 0) {
            wordFrequency[index].count++;
            return;
        }

        index++;
    }

    strcpy(wordFrequency[index].word, word);
    wordFrequency[index].count = 1;
}

void printTopNWords(WordFrequency* wordFrequency, int n) {
    qsort(wordFrequency, MAX_WORDS, sizeof(WordFrequency), compareWords);

    printf("Top %d words:\n", n);

    for (int i = 0; i < n && wordFrequency[i].word[0]!= '\0'; i++) {
        printf("%s: %d\n", wordFrequency[i].word, wordFrequency[i].count);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    WordFrequency wordFrequency[MAX_WORDS];

    initializeWordFrequency(wordFrequency);

    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        char* token = strtok(input, ",.?!;:");

        while (token!= NULL) {
            updateWordFrequency(wordFrequency, token);

            token = strtok(NULL, ",.?!;:");
        }
    }

    printTopNWords(wordFrequency, 10);

    return 0;
}