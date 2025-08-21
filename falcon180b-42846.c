//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: safe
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

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }
}

int main() {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *token = strtok(line, ",.!?;:");

        while (token!= NULL) {
            int wordLength = strlen(token);

            if (wordLength > MAX_WORD_LENGTH) {
                printf("Warning: word '%s' is too long and will be truncated.\n", token);
                wordLength = MAX_WORD_LENGTH;
            }

            strncpy(wordFrequencies[numWords].word, token, wordLength);
            wordFrequencies[numWords].count = 1;
            numWords++;

            if (numWords == MAX_WORDS) {
                printf("Warning: maximum number of words (%d) reached.\n", MAX_WORDS);
                break;
            }

            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}