//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = a;
    const WordFrequency *wordB = b;
    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencyTable(WordFrequency *wordFrequencyTable, int numWords) {
    qsort(wordFrequencyTable, numWords, sizeof(WordFrequency), compareWords);
    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordFrequencyTable[i].word, wordFrequencyTable[i].frequency);
    }
}

int main() {
    FILE *inputFile;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    int wordLength;
    int numWords = 0;
    WordFrequency wordFrequencyTable[MAX_WORDS];

    // Open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Failed to open input file.\n");
        exit(1);
    }

    // Read input file and count word frequencies
    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        int wordStart = 0;
        while ((wordStart < strlen(line)) && isspace(line[wordStart])) {
            wordStart++;
        }
        if (wordStart >= strlen(line)) {
            continue;
        }
        wordLength = 0;
        while ((wordStart + wordLength < strlen(line)) &&!isspace(line[wordStart + wordLength])) {
            word[wordLength] = tolower(line[wordStart + wordLength]);
            wordLength++;
        }
        word[wordLength] = '\0';
        for (int i = 0; i < numWords; i++) {
            if (strcmp(wordFrequencyTable[i].word, word) == 0) {
                wordFrequencyTable[i].frequency++;
                break;
            }
        }
        if (numWords >= MAX_WORDS) {
            printf("Warning: Maximum number of words (%d) reached.\n", MAX_WORDS);
            break;
        } else {
            strcpy(wordFrequencyTable[numWords].word, word);
            wordFrequencyTable[numWords].frequency = 1;
            numWords++;
        }
    }

    // Close input file
    fclose(inputFile);

    // Print word frequency table
    printWordFrequencyTable(wordFrequencyTable, numWords);

    return 0;
}