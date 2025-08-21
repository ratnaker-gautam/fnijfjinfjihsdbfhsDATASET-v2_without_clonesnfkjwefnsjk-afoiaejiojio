//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    WordCount* word1 = (WordCount*)a;
    WordCount* word2 = (WordCount*)b;

    return strcmp(word1->word, word2->word);
}

void countWords(char* text, WordCount* wordCounts, int numWords) {
    char* word = strtok(text, ",.?!;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(word, wordCounts[i].word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }
        if (i == numWords) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Too many unique words.\n");
                exit(1);
            }
            strncpy(wordCounts[numWords].word, word, MAX_WORD_LENGTH - 1);
            wordCounts[numWords].word[MAX_WORD_LENGTH - 1] = '\0';
            wordCounts[numWords].count = 1;
            numWords++;
        }
        word = strtok(NULL, ",.?!;:");
    }
}

void printWordCounts(WordCount* wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    printf("Word Counts:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    char text[1000000];
    printf("Enter text:\n");
    fgets(text, sizeof(text), stdin);

    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    countWords(text, wordCounts, numWords);

    printWordCounts(wordCounts, numWords);

    return 0;
}