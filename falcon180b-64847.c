//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = (const WordFrequency*)a;
    const WordFrequency* wordB = (const WordFrequency*)b;

    return strcmp(wordA->word, wordB->word);
}

void printWordFrequency(WordFrequency* wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%-20s %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[1000];
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int wordLength = strlen(word);
            if (wordLength > MAX_WORD_LENGTH) {
                wordLength = MAX_WORD_LENGTH;
            }

            for (int i = 0; i < wordLength; i++) {
                word[i] = tolower(word[i]);
            }

            int index = 0;
            while (index < numWords && strcmp(wordFrequencies[index].word, word)!= 0) {
                index++;
            }

            if (index == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    break;
                }

                strncpy(wordFrequencies[numWords].word, word, MAX_WORD_LENGTH);
                wordFrequencies[numWords].count = 1;
                numWords++;
            } else {
                wordFrequencies[index].count++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    printWordFrequency(wordFrequencies, numWords);

    return 0;
}