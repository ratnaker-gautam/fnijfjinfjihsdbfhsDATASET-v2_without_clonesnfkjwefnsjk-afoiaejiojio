//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 1000000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} WordFrequency;

bool compare(const void *a, const void *b) {
    WordFrequency *freqA = (WordFrequency *) a;
    WordFrequency *freqB = (WordFrequency *) b;

    if (freqA->count > freqB->count) {
        return true;
    } else if (freqA->count < freqB->count) {
        return false;
    } else {
        return strcmp(freqA->word, freqB->word) > 0;
    }
}

int main() {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    WordFrequency *wordFrequencies = (WordFrequency *) malloc(MAX_WORDS * sizeof(WordFrequency));
    memset(wordFrequencies, 0, MAX_WORDS * sizeof(WordFrequency));

    char ch;
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            char word[WORD_LENGTH] = { 0 };
            int i = 0;

            while (isalpha(ch)) {
                word[i++] = tolower(ch);
                ch = fgetc(file);
            }

            word[i] = '\0';

            WordFrequency *freq = (WordFrequency *) bsearch(&word, wordFrequencies, MAX_WORDS, sizeof(WordFrequency), compare);

            if (freq == NULL) {
                freq = (WordFrequency *) realloc(wordFrequencies, (MAX_WORDS + 1) * sizeof(WordFrequency));
                freq->count = 1;
                strcpy(freq->word, word);
                wordFrequencies = freq;
            } else {
                freq->count++;
            }
        }
    }

    fclose(file);

    qsort(wordFrequencies, MAX_WORDS, sizeof(WordFrequency), compare);

    printf("Word\t\tFrequency\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordFrequencies[i].count > 0) {
            printf("%s\t\t%d\n", wordFrequencies[i].word, wordFrequencies[i].count);
        }
    }

    free(wordFrequencies);

    return 0;
}