//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = a;
    const WordFrequency *wordB = b;

    return strcmp(wordA->word, wordB->word);
}

void printWordFrequency(WordFrequency *wordFrequency, int numWords) {
    qsort(wordFrequency, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequency[i].word, wordFrequency[i].frequency);
    }
}

int main() {
    FILE *file = fopen("input.txt", "r");
    char line[MAX_WORD_LENGTH];
    int numWords = 0;
    WordFrequency wordFrequency[MAX_WORDS];

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.!?;:\"'");

        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Maximum number of words exceeded.\n");
                return 1;
            }

            int wordLength = strlen(word);
            if (wordLength > MAX_WORD_LENGTH) {
                printf("Error: Word length exceeds maximum allowed.\n");
                return 1;
            }

            strcpy(wordFrequency[numWords].word, word);
            wordFrequency[numWords].frequency = 1;
            numWords++;

            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    printWordFrequency(wordFrequency, numWords);

    return 0;
}