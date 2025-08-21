//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

typedef struct {
    char *word;
    int count;
} WordFrequency;

void initializeFrequencyTable(WordFrequency *table, int tableSize) {
    for (int i = 0; i < tableSize; i++) {
        table[i].word = NULL;
        table[i].count = 0;
    }
}

void addWordToFrequencyTable(WordFrequency *table, int tableSize, char *word) {
    int index = 0;
    while (table[index].word!= NULL && strcmp(table[index].word, word)!= 0) {
        index++;
    }
    if (table[index].word == NULL) {
        table[index].word = strdup(word);
        table[index].count = 1;
    } else {
        table[index].count++;
    }
}

void printFrequencyTable(WordFrequency *table, int tableSize) {
    for (int i = 0; i < tableSize; i++) {
        if (table[i].word!= NULL) {
            printf("%s: %d\n", table[i].word, table[i].count);
        }
    }
}

int main() {
    FILE *inputFile;
    char inputBuffer[MAX_SENTENCE_LENGTH];
    char *token;
    WordFrequency frequencyTable[MAX_WORD_LENGTH];
    int tableSize = 0;

    initializeFrequencyTable(frequencyTable, MAX_WORD_LENGTH);

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(inputBuffer, MAX_SENTENCE_LENGTH, inputFile)!= NULL) {
        token = strtok(inputBuffer, " \t\n\r\f.,!?;:");
        while (token!= NULL) {
            addWordToFrequencyTable(frequencyTable, MAX_WORD_LENGTH, token);
            token = strtok(NULL, " \t\n\r\f.,!?;:");
        }
    }

    fclose(inputFile);

    printFrequencyTable(frequencyTable, tableSize);

    return 0;
}