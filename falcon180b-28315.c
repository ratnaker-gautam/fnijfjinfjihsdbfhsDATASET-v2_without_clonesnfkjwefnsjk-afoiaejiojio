//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void addWord(WordFrequency *wordArray, int numWords, char *word) {
    for (int i = 0; i < numWords; i++) {
        if (strcmp(wordArray[i].word, word) == 0) {
            wordArray[i].count++;
            return;
        }
    }
    if (numWords < MAX_WORDS) {
        strcpy(wordArray[numWords].word, word);
        wordArray[numWords].count = 1;
        numWords++;
    }
}

void printWordFrequencies(WordFrequency *wordArray, int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordArray[i].word, wordArray[i].count);
    }
}

int main() {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequency wordArray[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            int length = strlen(token);
            if (length > MAX_WORD_LENGTH) {
                printf("Word '%s' is too long.\n", token);
                continue;
            }
            strcpy(word, token);
            for (int i = 0; i < length; i++) {
                if (!isalpha(word[i])) {
                    word[i] = tolower(word[i]);
                }
            }
            addWord(wordArray, numWords, word);
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(inputFile);
    printWordFrequencies(wordArray, numWords);

    return 0;
}