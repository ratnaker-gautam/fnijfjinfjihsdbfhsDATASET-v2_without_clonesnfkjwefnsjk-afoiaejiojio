//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS_SIZE 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

bool compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = a;
    const WordFrequency* wordB = b;
    return strcmp(wordA->word, wordB->word) < 0;
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    char inputLine[MAX_WORD_LENGTH];
    WordFrequency wordFrequencies[MAX_WORDS_SIZE] = { 0 };
    int numWords = 0;

    while (fgets(inputLine, MAX_WORD_LENGTH, inputFile)!= NULL) {
        char* word = strtok(inputLine, ",.?!;:");
        while (word!= NULL) {
            int wordLength = strlen(word);
            if (wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
                for (int i = 0; i < numWords; i++) {
                    if (strcmp(wordFrequencies[i].word, word) == 0) {
                        wordFrequencies[i].frequency++;
                        break;
                    }
                }
                if (numWords >= MAX_WORDS_SIZE) {
                    printf("Error: too many unique words.\n");
                    fclose(inputFile);
                    return 1;
                }
                strcpy(wordFrequencies[numWords].word, word);
                wordFrequencies[numWords].frequency = 1;
                numWords++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    printf("Word frequencies:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }

    return 0;
}