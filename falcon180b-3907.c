//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char* word;
    int count;
} WordFrequency;

void initializeFrequencyTable(WordFrequency* freqTable, int tableSize) {
    for (int i = 0; i < tableSize; i++) {
        freqTable[i].word = NULL;
        freqTable[i].count = 0;
    }
}

int compareWords(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

void printFrequencyTable(WordFrequency* freqTable, int tableSize) {
    qsort(freqTable, tableSize, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < tableSize; i++) {
        if (freqTable[i].word!= NULL) {
            printf("%s: %d\n", freqTable[i].word, freqTable[i].count);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file '%s'.\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    WordFrequency freqTable[MAX_WORD_LENGTH];
    initializeFrequencyTable(freqTable, MAX_WORD_LENGTH);

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char* word = strtok(line, ",.!?;:\"'");

        while (word!= NULL) {
            int wordLength = strlen(word);
            if (wordLength > MAX_WORD_LENGTH) {
                wordLength = MAX_WORD_LENGTH;
            }

            char* lowerCaseWord = malloc(wordLength + 1);
            strncpy(lowerCaseWord, word, wordLength);
            lowerCaseWord[wordLength] = '\0';

            for (int i = 0; i < wordLength; i++) {
                lowerCaseWord[i] = tolower(lowerCaseWord[i]);
            }

            WordFrequency* foundWord = bsearch(lowerCaseWord, freqTable, MAX_WORD_LENGTH, sizeof(WordFrequency), compareWords);

            if (foundWord == NULL) {
                if (freqTable[0].word == NULL) {
                    freqTable[0].word = strdup(lowerCaseWord);
                } else {
                    free(freqTable[0].word);
                    freqTable[0].word = strdup(lowerCaseWord);
                }
            } else {
                foundWord->count++;
            }

            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(file);

    printFrequencyTable(freqTable, MAX_WORD_LENGTH);

    return 0;
}