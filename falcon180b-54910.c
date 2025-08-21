//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: retro
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compareWords(const void *a, const void *b) {
    struct WordFrequency *wordA = (struct WordFrequency *)a;
    struct WordFrequency *wordB = (struct WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *inputFile;
    char inputBuffer[100000];
    char wordBuffer[MAX_WORD_LENGTH];
    struct WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;
    int i;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    fseek(inputFile, 0, SEEK_END);
    int fileSize = ftell(inputFile);
    fseek(inputFile, 0, SEEK_SET);

    fread(inputBuffer, fileSize, 1, inputFile);
    fclose(inputFile);

    char *token = strtok(inputBuffer, ",.?!;:\"'`-");
    while (token!= NULL) {
        strcpy(wordBuffer, token);
        for (i = 0; i < strlen(wordBuffer); i++) {
            wordBuffer[i] = tolower(wordBuffer[i]);
        }

        int wordFound = 0;
        for (i = 0; i < numWords; i++) {
            if (strcmp(wordBuffer, wordFrequencies[i].word) == 0) {
                wordFrequencies[i].frequency++;
                wordFound = 1;
                break;
            }
        }

        if (!wordFound) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                return 1;
            }

            strcpy(wordFrequencies[numWords].word, wordBuffer);
            wordFrequencies[numWords].frequency = 1;
            numWords++;
        }

        token = strtok(NULL, ",.?!;:\"'`-");
    }

    qsort(wordFrequencies, numWords, sizeof(struct WordFrequency), compareWords);

    printf("Word\tFrequency\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }

    return 0;
}