//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    char *word;
    WordFrequency wordFrequencyTable[MAX_WORDS];
    int numWords = 0;
    int i, j;

    // Initialize all word frequencies to 0
    for (i = 0; i < MAX_WORDS; i++) {
        wordFrequencyTable[i].count = 0;
    }

    // Open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    // Read input file and count word frequencies
    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, wordFrequencyTable[i].word) == 0) {
                    wordFrequencyTable[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                // Add new word to table
                strcpy(wordFrequencyTable[numWords].word, word);
                wordFrequencyTable[numWords].count = 1;
                numWords++;
                if (numWords >= MAX_WORDS) {
                    printf("Warning: Maximum number of words reached.\n");
                    break;
                }
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    // Sort words by frequency
    for (i = 0; i < numWords - 1; i++) {
        for (j = i + 1; j < numWords; j++) {
            if (wordFrequencyTable[j].count > wordFrequencyTable[i].count) {
                WordFrequency temp = wordFrequencyTable[i];
                wordFrequencyTable[i] = wordFrequencyTable[j];
                wordFrequencyTable[j] = temp;
            }
        }
    }

    // Print word frequencies
    printf("Word frequencies:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencyTable[i].word, wordFrequencyTable[i].count);
    }

    // Close input file
    fclose(inputFile);

    return 0;
}