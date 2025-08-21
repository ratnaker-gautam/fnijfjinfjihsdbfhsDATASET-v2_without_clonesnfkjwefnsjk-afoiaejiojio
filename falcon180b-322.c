//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void initializeFrequencyTable(WordFrequency* frequencyTable) {
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(frequencyTable[i].word, "");
        frequencyTable[i].count = 0;
    }
}

void readInputFile(FILE* inputFile, WordFrequency* frequencyTable) {
    char word[MAX_WORD_LENGTH];
    while (fscanf(inputFile, "%s", word)!= EOF) {
        int length = strlen(word);
        if (length > 0 && length <= MAX_WORD_LENGTH) {
            word[length - 1] = tolower(word[length - 1]);
            strcpy(frequencyTable[hash(word) % MAX_WORDS].word, word);
            frequencyTable[hash(word) % MAX_WORDS].count++;
        }
    }
}

int hash(char* word) {
    int sum = 0;
    for (int i = 0; i < strlen(word); i++) {
        sum += tolower(word[i]) - 'a';
    }
    return sum % MAX_WORDS;
}

void writeOutputFile(FILE* outputFile, WordFrequency* frequencyTable) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (frequencyTable[i].count > 0) {
            fprintf(outputFile, "%s %d\n", frequencyTable[i].word, frequencyTable[i].count);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    FILE* inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    FILE* outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        printf("Error opening output file.\n");
        fclose(inputFile);
        return 1;
    }

    WordFrequency frequencyTable[MAX_WORDS];
    initializeFrequencyTable(frequencyTable);

    readInputFile(inputFile, frequencyTable);

    writeOutputFile(outputFile, frequencyTable);

    fclose(inputFile);
    fclose(outputFile);

    return 0;
}