//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 1000000
#define WORD_MAX_LENGTH 100

typedef struct {
    char word[WORD_MAX_LENGTH];
    int frequency;
} WordFrequency;

bool compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = (const WordFrequency*)a;
    const WordFrequency* wordB = (const WordFrequency*)b;
    return strcmp(wordA->word, wordB->word) < 0;
}

int main() {
    char inputBuffer[100000];
    char wordBuffer[WORD_MAX_LENGTH];
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }
    while (fgets(inputBuffer, sizeof(inputBuffer), inputFile)!= NULL) {
        char* token = strtok(inputBuffer, ",.?!;:");
        while (token!= NULL) {
            int tokenLength = strlen(token);
            if (tokenLength > WORD_MAX_LENGTH) {
                tokenLength = WORD_MAX_LENGTH;
            }
            strncpy(wordBuffer, token, tokenLength);
            wordBuffer[tokenLength] = '\0';
            for (int i = 0; i < tokenLength; i++) {
                wordBuffer[i] = tolower(wordBuffer[i]);
            }
            WordFrequency* word = (WordFrequency*)bsearch(&wordBuffer, wordFrequencies, numWords, sizeof(WordFrequency), compareWords);
            if (word == NULL) {
                if (numWords >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    break;
                }
                strcpy(word->word, wordBuffer);
                word->frequency = 1;
                numWords++;
            } else {
                word->frequency++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }
    fclose(inputFile);
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
    return 0;
}