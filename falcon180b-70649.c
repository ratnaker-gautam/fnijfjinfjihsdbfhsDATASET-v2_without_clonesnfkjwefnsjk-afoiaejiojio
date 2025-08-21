//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void initialize(WordFrequency* wordFrequencyArray) {
    int i;
    for (i = 0; i < MAX_NUM_WORDS; i++) {
        wordFrequencyArray[i].frequency = 0;
        wordFrequencyArray[i].word[0] = '\0';
    }
}

void addWord(WordFrequency* wordFrequencyArray, char* word) {
    int i;
    for (i = 0; i < MAX_NUM_WORDS; i++) {
        if (strcmp(wordFrequencyArray[i].word, word) == 0) {
            wordFrequencyArray[i].frequency++;
            return;
        }
    }
    if (wordFrequencyArray[MAX_NUM_WORDS - 1].word[0]!= '\0') {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(wordFrequencyArray[MAX_NUM_WORDS - 1].word, word);
    wordFrequencyArray[MAX_NUM_WORDS - 1].frequency = 1;
}

void printWordFrequencies(WordFrequency* wordFrequencyArray) {
    int i;
    for (i = 0; i < MAX_NUM_WORDS; i++) {
        if (wordFrequencyArray[i].word[0]!= '\0') {
            printf("%s: %d\n", wordFrequencyArray[i].word, wordFrequencyArray[i].frequency);
        }
    }
}

int main() {
    FILE* file;
    char word[MAX_WORD_LENGTH];
    WordFrequency wordFrequencyArray[MAX_NUM_WORDS];
    initialize(wordFrequencyArray);

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fscanf(file, "%s", word)!= EOF) {
        addWord(wordFrequencyArray, word);
    }

    fclose(file);

    printWordFrequencies(wordFrequencyArray);

    return 0;
}