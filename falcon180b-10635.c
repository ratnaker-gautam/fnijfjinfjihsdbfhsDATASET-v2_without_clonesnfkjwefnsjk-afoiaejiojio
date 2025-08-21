//Falcon-180B DATASET v1.0 Category: Data mining ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void initializeFrequencyTable(WordFrequency* frequencyTable) {
    for (int i = 0; i < MAX_WORDS; i++) {
        frequencyTable[i].frequency = 0;
    }
}

int compareWords(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

void processWord(char* word, WordFrequency* frequencyTable) {
    char* lowercaseWord = malloc(MAX_WORD_LENGTH);
    strcpy(lowercaseWord, word);
    for (int i = 0; i < strlen(lowercaseWord); i++) {
        lowercaseWord[i] = tolower(lowercaseWord[i]);
    }
    int index = strlen(lowercaseWord);
    frequencyTable[index].frequency++;
    free(lowercaseWord);
}

void printFrequencyTable(WordFrequency* frequencyTable) {
    qsort(frequencyTable, MAX_WORDS, sizeof(WordFrequency), compareWords);
    for (int i = 0; i < MAX_WORDS; i++) {
        if (frequencyTable[i].frequency > 0) {
            printf("%s: %d\n", frequencyTable[i].word, frequencyTable[i].frequency);
        }
    }
}

int main() {
    char inputBuffer[MAX_WORD_LENGTH];
    WordFrequency frequencyTable[MAX_WORDS];
    initializeFrequencyTable(frequencyTable);
    while (fgets(inputBuffer, MAX_WORD_LENGTH, stdin)!= NULL) {
        char* token = strtok(inputBuffer, ",.?!;:");
        while (token!= NULL) {
            processWord(token, frequencyTable);
            token = strtok(NULL, ",.?!;:");
        }
    }
    printFrequencyTable(frequencyTable);
    return 0;
}