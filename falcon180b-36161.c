//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void InitializeFrequencyArray(WordFrequency* frequencyArray) {
    int i;
    for (i = 0; i < MAX_WORD_COUNT; i++) {
        frequencyArray[i].word[0] = '\0';
        frequencyArray[i].count = 0;
    }
}

int CompareWords(const void* a, const void* b) {
    WordFrequency* wordA = (WordFrequency*)a;
    WordFrequency* wordB = (WordFrequency*)b;
    return strcmp(wordA->word, wordB->word);
}

void PrintFrequencyArray(WordFrequency* frequencyArray) {
    int i;
    for (i = 0; i < MAX_WORD_COUNT; i++) {
        if (frequencyArray[i].word[0]!= '\0') {
            printf("%s: %d\n", frequencyArray[i].word, frequencyArray[i].count);
        }
    }
}

int main() {
    FILE* inputFile;
    char inputBuffer[1024];
    WordFrequency frequencyArray[MAX_WORD_COUNT];
    InitializeFrequencyArray(frequencyArray);

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(inputBuffer, sizeof(inputBuffer), inputFile)!= NULL) {
        char* wordStart = inputBuffer;
        char* wordEnd = inputBuffer;
        while (isspace(*wordEnd)) {
            wordEnd++;
        }
        while (!isspace(*wordEnd)) {
            wordEnd++;
        }
        *wordEnd = '\0';

        WordFrequency* wordFrequency = (WordFrequency*)bsearch(&inputBuffer, frequencyArray, MAX_WORD_COUNT, sizeof(WordFrequency), CompareWords);
        if (wordFrequency == NULL) {
            if (frequencyArray[0].word[0] == '\0') {
                strncpy(frequencyArray[0].word, wordStart, MAX_WORD_LENGTH);
            } else {
                printf("Error: Maximum word count exceeded.\n");
                return 1;
            }
        }
        wordFrequency->count++;
    }

    fclose(inputFile);

    PrintFrequencyArray(frequencyArray);

    return 0;
}