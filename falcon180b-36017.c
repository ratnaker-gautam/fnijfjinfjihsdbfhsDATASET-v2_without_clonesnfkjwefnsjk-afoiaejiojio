//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void addWord(WordFrequency *wordFrequencies, int numWords, char *word) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(wordFrequencies[i].word, word) == 0) {
            wordFrequencies[i].frequency++;
            return;
        }
    }
    if (numWords == MAX_WORDS) {
        printf("Error: Maximum number of words reached!\n");
        exit(1);
    }
    strcpy(wordFrequencies[numWords].word, word);
    wordFrequencies[numWords].frequency = 1;
    numWords++;
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    FILE *inputFile;
    char inputBuffer[1024];
    char word[MAX_WORD_LENGTH];
    int wordLength;
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file!\n");
        exit(1);
    }

    while (fgets(inputBuffer, sizeof(inputBuffer), inputFile)!= NULL) {
        inputBuffer[strcspn(inputBuffer, "\n")] = '\0'; // Remove newline character
        wordLength = 0;
        while (isspace(inputBuffer[wordLength])) {
            wordLength++;
        }
        strncpy(word, inputBuffer + wordLength, MAX_WORD_LENGTH - 1);
        word[MAX_WORD_LENGTH - 1] = '\0';
        addWord(wordFrequencies, numWords, word);
    }

    fclose(inputFile);

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}