//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wc1 = (const WordCount*)a;
    const WordCount* wc2 = (const WordCount*)b;

    return strcmp(wc1->word, wc2->word);
}

int main() {
    char inputString[1000000];
    char* token;
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    printf("Enter a string of text: ");
    fgets(inputString, sizeof(inputString), stdin);

    token = strtok(inputString, ",.?!;:");
    while (token!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Maximum number of words reached.\n");
            exit(1);
        }

        int wordLength = strlen(token);
        if (wordLength >= MAX_WORD_LENGTH) {
            printf("Error: Word is too long.\n");
            exit(1);
        }

        strcpy(wordCounts[numWords].word, token);
        wordCounts[numWords].count = 1;
        numWords++;

        token = strtok(NULL, ",.?!;:");
    }

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}