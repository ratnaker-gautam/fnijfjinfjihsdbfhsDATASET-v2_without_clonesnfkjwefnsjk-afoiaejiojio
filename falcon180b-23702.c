//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *word1 = a;
    const WordFrequency *word2 = b;

    return strcmp(word1->word, word2->word);
}

void addWord(WordFrequency *wordFrequencies, int numWords, char *newWord) {
    int i;

    for (i = 0; i < numWords; i++) {
        if (strcmp(wordFrequencies[i].word, newWord) == 0) {
            wordFrequencies[i].frequency++;
            return;
        }
    }

    strncpy(wordFrequencies[numWords].word, newWord, MAX_WORD_LENGTH);
    wordFrequencies[numWords].frequency = 1;
    numWords++;
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    FILE *inputFile;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char *token = strtok(line, ",.!?;:");

        while (token!= NULL) {
            int length = strlen(token);

            if (length > MAX_WORD_LENGTH) {
                length = MAX_WORD_LENGTH;
            }

            strncpy(word, token, length);
            word[length] = '\0';

            addWord(wordFrequencies, numWords, word);

            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(inputFile);
    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}