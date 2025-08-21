//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void initializeWordFrequency(WordFrequency* wordFrequency, char* word) {
    strcpy(wordFrequency->word, word);
    wordFrequency->frequency = 0;
}

bool compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = (const WordFrequency*)a;
    const WordFrequency* wordB = (const WordFrequency*)b;
    return strcmp(wordA->word, wordB->word) > 0;
}

void printWordFrequency(WordFrequency* wordFrequency, int numWords) {
    qsort(wordFrequency, numWords, sizeof(WordFrequency), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequency[i].word, wordFrequency[i].frequency);
    }
}

int main() {
    FILE* file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequency wordFrequency[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int wordLength = strlen(line);
        bool isFirstWord = true;

        for (int i = 0; i < wordLength; i++) {
            if (isalpha(line[i])) {
                if (isFirstWord) {
                    strcpy(word, "");
                    isFirstWord = false;
                }
                strcat(word, tolower(line[i]));
            } else {
                if (!isFirstWord) {
                    initializeWordFrequency(&wordFrequency[numWords], word);
                    numWords++;
                    isFirstWord = true;
                }
            }
        }

        if (!isFirstWord) {
            initializeWordFrequency(&wordFrequency[numWords], word);
            numWords++;
        }
    }

    fclose(file);

    printWordFrequency(wordFrequency, numWords);

    return 0;
}