//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void readInput(char* input, int* inputLength) {
    printf("Enter the text to translate: ");
    fgets(input, MAX_WORD_LENGTH, stdin);
    *inputLength = strlen(input);
}

void tokenize(char* input, int inputLength, char** tokens, int* numTokens) {
    int i = 0;
    char* token = strtok(input, " ");

    while (token!= NULL) {
        tokens[i] = token;
        i++;
        token = strtok(NULL, " ");
    }

    *numTokens = i;
}

void translateWords(char** tokens, int numTokens, WordCount* wordCounts, int numWordCounts) {
    for (int i = 0; i < numTokens; i++) {
        int found = 0;

        for (int j = 0; j < numWordCounts; j++) {
            if (strcmp(tokens[i], wordCounts[j].word) == 0) {
                wordCounts[j].count++;
                found = 1;
                break;
            }
        }

        if (!found) {
            strcpy(wordCounts[numWordCounts - 1].word, tokens[i]);
            wordCounts[numWordCounts - 1].count = 1;
            numWordCounts++;
        }
    }
}

void printWordCounts(WordCount* wordCounts, int numWordCounts) {
    printf("Word\tCount\n");

    for (int i = 0; i < numWordCounts; i++) {
        printf("%s\t%d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    int inputLength;
    char* tokens[MAX_WORDS];
    int numTokens;
    WordCount wordCounts[MAX_WORDS];
    int numWordCounts = 0;

    readInput(input, &inputLength);
    tokenize(input, inputLength, tokens, &numTokens);
    translateWords(tokens, numTokens, wordCounts, &numWordCounts);
    printWordCounts(wordCounts, numWordCounts);

    return 0;
}