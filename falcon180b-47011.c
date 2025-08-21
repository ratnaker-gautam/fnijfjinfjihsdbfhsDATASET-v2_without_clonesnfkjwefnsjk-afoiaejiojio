//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_NUM_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void initializeFrequencyTable(WordFrequency* frequencyTable, int numWords) {
    for (int i = 0; i < numWords; i++) {
        frequencyTable[i].frequency = 0;
    }
}

int getFrequency(WordFrequency* frequencyTable, int numWords, char* word) {
    for (int i = 0; i < numWords; i++) {
        if (strcmp(frequencyTable[i].word, word) == 0) {
            return frequencyTable[i].frequency;
        }
    }
    return 0;
}

void updateFrequencyTable(WordFrequency* frequencyTable, int numWords, char* word) {
    for (int i = 0; i < numWords; i++) {
        if (strcmp(frequencyTable[i].word, word) == 0) {
            frequencyTable[i].frequency++;
            return;
        }
    }
    if (numWords < MAX_NUM_WORDS) {
        strcpy(frequencyTable[numWords].word, word);
        frequencyTable[numWords].frequency++;
        numWords++;
    }
}

void printFrequencyTable(WordFrequency* frequencyTable, int numWords) {
    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", frequencyTable[i].word, frequencyTable[i].frequency);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequency frequencyTable[MAX_NUM_WORDS];
    int numWords = 0;

    initializeFrequencyTable(frequencyTable, MAX_NUM_WORDS);

    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        input[strcspn(input, "\n")] = '\0';
        int length = strlen(input);
        if (length > 0) {
            char* token = strtok(input, ",.?!;:\"'");
            while (token!= NULL) {
                strcpy(word, token);
                updateFrequencyTable(frequencyTable, numWords, word);
                token = strtok(NULL, ",.?!;:\"'");
            }
        }
    }

    printFrequencyTable(frequencyTable, numWords);

    return 0;
}