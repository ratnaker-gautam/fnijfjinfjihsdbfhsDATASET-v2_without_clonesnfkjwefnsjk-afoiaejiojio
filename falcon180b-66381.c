//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_WORDS];
    int numWords;
} TextAnalysis;

void initializeTextAnalysis(TextAnalysis* analysis) {
    analysis->numWords = 0;
}

int addWordToAnalysis(TextAnalysis* analysis, const char* word) {
    int i;
    for (i = 0; i < analysis->numWords; i++) {
        if (strcmp(analysis->words[i].word, word) == 0) {
            analysis->words[i].frequency++;
            return i;
        }
    }
    if (analysis->numWords >= MAX_WORDS) {
        return -1;
    }
    strcpy(analysis->words[analysis->numWords].word, word);
    analysis->words[analysis->numWords].frequency = 1;
    analysis->numWords++;
    return analysis->numWords - 1;
}

void printWordFrequencies(const TextAnalysis* analysis) {
    int i;
    for (i = 0; i < analysis->numWords; i++) {
        printf("%s: %d\n", analysis->words[i].word, analysis->words[i].frequency);
    }
}

int main() {
    FILE* inputFile;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int wordLength;
    TextAnalysis analysis;

    initializeTextAnalysis(&analysis);

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        int i;
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                word[wordLength++] = tolower(line[i]);
            } else {
                if (wordLength > 0) {
                    addWordToAnalysis(&analysis, word);
                    wordLength = 0;
                }
            }
        }
        if (wordLength > 0) {
            addWordToAnalysis(&analysis, word);
            wordLength = 0;
        }
    }

    fclose(inputFile);

    printWordFrequencies(&analysis);

    return 0;
}