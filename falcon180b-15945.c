//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = (const WordFrequency*)a;
    const WordFrequency* wordB = (const WordFrequency*)b;

    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(WordFrequency* wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        char* word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            int wordLength = strlen(word);
            if (wordLength > MAX_WORD_LENGTH) {
                printf("Warning: Word '%s' is too long and will be truncated.\n", word);
                wordLength = MAX_WORD_LENGTH;
            }

            for (int i = 0; i < wordLength; i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                    wordLength = i;
                    break;
                }
            }

            for (int i = 0; i < numWords; i++) {
                if (strcmp(wordFrequencies[i].word, word) == 0) {
                    wordFrequencies[i].count++;
                    break;
                }
            }

            if (numWords >= MAX_WORDS) {
                printf("Warning: Maximum number of words reached.\n");
                break;
            }

            strcpy(wordFrequencies[numWords].word, word);
            wordFrequencies[numWords].count = 1;
            numWords++;

            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(inputFile);

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}