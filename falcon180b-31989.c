//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = (const WordFrequency*)a;
    const WordFrequency* wordB = (const WordFrequency*)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Unable to open input file.\n");
        return 1;
    }

    char line[100];
    int numWords = 0;

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char* token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            numWords++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    WordFrequency* words = malloc(sizeof(WordFrequency) * numWords);

    rewind(inputFile);
    int wordIndex = 0;

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char* token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int wordLength = strlen(token);
            if (wordLength > MAX_WORD_LENGTH) {
                printf("Error: Word '%s' is too long.\n", token);
                return 1;
            }

            strcpy(words[wordIndex].word, token);
            words[wordIndex].frequency = 1;

            wordIndex++;

            token = strtok(NULL, ",.?!;:");
        }
    }

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    FILE* outputFile = fopen("output.txt", "w");
    if (outputFile == NULL) {
        printf("Error: Unable to open output file.\n");
        return 1;
    }

    for (int i = 0; i < numWords; i++) {
        fprintf(outputFile, "%s %d\n", words[i].word, words[i].frequency);
    }

    fclose(inputFile);
    fclose(outputFile);

    return 0;
}