//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void InitializeFrequencyTable(WordFrequency* frequencyTable) {
    for (int i = 0; i < MAX_WORDS; i++) {
        frequencyTable[i].word[0] = '\0';
        frequencyTable[i].count = 0;
    }
}

int CompareWords(const void* a, const void* b) {
    const WordFrequency* wordA = (const WordFrequency*)a;
    const WordFrequency* wordB = (const WordFrequency*)b;

    return strcmp(wordA->word, wordB->word);
}

void PrintFrequencyTable(WordFrequency* frequencyTable) {
    qsort(frequencyTable, MAX_WORDS, sizeof(WordFrequency), CompareWords);

    for (int i = 0; i < MAX_WORDS; i++) {
        if (frequencyTable[i].word[0]!= '\0') {
            printf("%s: %d\n", frequencyTable[i].word, frequencyTable[i].count);
        }
    }
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    WordFrequency frequencyTable[MAX_WORDS];
    InitializeFrequencyTable(frequencyTable);

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        char* word = strtok(line, ",.?!");
        while (word!= NULL) {
            int index = 0;
            while (index < MAX_WORDS && frequencyTable[index].word[0]!= '\0') {
                if (strcmp(frequencyTable[index].word, word) == 0) {
                    frequencyTable[index].count++;
                    break;
                }
                index++;
            }
            if (index == MAX_WORDS) {
                strcpy(frequencyTable[index].word, word);
                frequencyTable[index].count = 1;
            }
            word = strtok(NULL, ",.?!");
        }
    }

    fclose(inputFile);

    PrintFrequencyTable(frequencyTable);

    return 0;
}