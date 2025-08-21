//Falcon-180B DATASET v1.0 Category: Data mining ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20
#define MIN_WORD_LENGTH 4

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void countWords(char *text, WordFrequency *wordFrequencies) {
    char *token = strtok(text, ",.?!;:");
    while (token!= NULL) {
        int len = strlen(token);
        if (len >= MIN_WORD_LENGTH && len <= MAX_WORD_LENGTH) {
            WordFrequency *word = (WordFrequency *)bsearch(token, wordFrequencies, MAX_WORDS, sizeof(WordFrequency), compareWords);
            if (word == NULL) {
                if (wordFrequencies->frequency == MAX_WORDS - 1) {
                    printf("Error: Too many unique words found.\n");
                    exit(1);
                }
                strcpy(word->word, token);
                word->frequency = 1;
                wordFrequencies->frequency++;
            } else {
                word->frequency++;
            }
        }
        token = strtok(NULL, ",.?!;:");
    }
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    char text[1000000];
    fread(text, sizeof(char), sizeof(text), file);
    fclose(file);

    WordFrequency wordFrequencies[MAX_WORDS];
    countWords(text, wordFrequencies);

    printWordFrequencies(wordFrequencies, wordFrequencies[0].frequency);

    return 0;
}