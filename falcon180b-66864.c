//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void initializeWordFrequency(WordFrequency *wordFrequency) {
    memset(wordFrequency, 0, sizeof(WordFrequency));
}

void incrementWordFrequency(WordFrequency *wordFrequency, const char *word) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(wordFrequency[i].word, word) == 0) {
            wordFrequency[i].count++;
            return;
        }
    }
    strncpy(wordFrequency[i].word, word, MAX_WORD_LENGTH - 1);
    wordFrequency[i].count = 1;
}

void printWordFrequency(WordFrequency *wordFrequency) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (wordFrequency[i].count > 0) {
            printf("%s: %d\n", wordFrequency[i].word, wordFrequency[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequency wordFrequency[MAX_WORDS];
    int wordIndex = 0;
    int wordLength;

    initializeWordFrequency(wordFrequency);

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        int i;
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                word[wordIndex] = tolower(line[i]);
                wordIndex++;
            } else {
                word[wordIndex] = '\0';
                wordLength = strlen(word);
                if (wordLength > 0) {
                    incrementWordFrequency(wordFrequency, word);
                }
                wordIndex = 0;
            }
        }
        if (wordIndex > 0) {
            word[wordIndex] = '\0';
            wordLength = strlen(word);
            if (wordLength > 0) {
                incrementWordFrequency(wordFrequency, word);
            }
        }
    }

    fclose(inputFile);

    printWordFrequency(wordFrequency);

    return 0;
}