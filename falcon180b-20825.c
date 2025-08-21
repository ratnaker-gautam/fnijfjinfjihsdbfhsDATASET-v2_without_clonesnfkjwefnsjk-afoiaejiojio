//Falcon-180B DATASET v1.0 Category: Text processing ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *inputFile;
    char inputBuffer[100000];
    char *inputPointer = inputBuffer;
    int inputLength = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(inputBuffer + inputLength, sizeof(inputBuffer) - inputLength, inputFile)!= NULL) {
        inputLength += strlen(inputBuffer + inputLength);
    }

    fclose(inputFile);

    char *word = strtok(inputBuffer, ",.?!;:");
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    while (word!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Too many words in input file.\n");
            return 1;
        }

        int wordLength = strlen(word);

        if (wordLength > MAX_WORD_LENGTH) {
            printf("Error: Word is too long.\n");
            return 1;
        }

        strcpy(wordFrequencies[numWords].word, word);
        wordFrequencies[numWords].frequency = 1;
        numWords++;

        word = strtok(NULL, ",.?!;:");
    }

    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    printf("Word frequencies:\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }

    return 0;
}