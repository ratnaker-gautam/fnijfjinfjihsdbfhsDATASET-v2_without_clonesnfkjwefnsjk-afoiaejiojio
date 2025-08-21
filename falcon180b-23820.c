//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void countWords(char *text, WordFrequency *wordFrequencies, int numWords) {
    char *word = strtok(text, ",.?!;:\"'");
    while (word!= NULL) {
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(word, wordFrequencies[i].word) == 0) {
                wordFrequencies[i].count++;
                break;
            }
        }
        if (i == numWords) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Maximum number of words exceeded.\n");
                exit(1);
            }
            strcpy(wordFrequencies[numWords].word, word);
            wordFrequencies[numWords].count = 1;
            numWords++;
        }
        word = strtok(NULL, ",.?!;:\"'");
    }
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);
    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }
}

int main() {
    char text[1000000];
    printf("Enter a text:\n");
    fgets(text, sizeof(text), stdin);
    int numWords = 0;
    WordFrequency wordFrequencies[MAX_WORDS];
    countWords(text, wordFrequencies, numWords);
    printWordFrequencies(wordFrequencies, numWords);
    return 0;
}