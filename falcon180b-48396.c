//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 50
#define MAX_NUM_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void addWord(WordFrequency *wordFrequencyArray, int numWords, char *word);
void printFrequency(WordFrequency *wordFrequencyArray, int numWords);

int main() {
    FILE *file;
    char ch;
    char word[MAX_WORD_LENGTH];
    int i = 0;
    int numWords = 0;
    WordFrequency wordFrequencyArray[MAX_NUM_WORDS];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word[i++] = tolower(ch);
        } else if (i > 0) {
            word[i] = '\0';
            addWord(wordFrequencyArray, numWords, word);
            i = 0;
        }
    }

    if (i > 0) {
        word[i] = '\0';
        addWord(wordFrequencyArray, numWords, word);
    }

    fclose(file);

    printFrequency(wordFrequencyArray, numWords);

    return 0;
}

void addWord(WordFrequency *wordFrequencyArray, int numWords, char *word) {
    int i;

    for (i = 0; i < numWords; i++) {
        if (strcmp(wordFrequencyArray[i].word, word) == 0) {
            wordFrequencyArray[i].frequency++;
            return;
        }
    }

    if (numWords >= MAX_NUM_WORDS) {
        printf("Error: Maximum number of words reached!\n");
        return;
    }

    strcpy(wordFrequencyArray[numWords].word, word);
    wordFrequencyArray[numWords].frequency = 1;
    numWords++;
}

void printFrequency(WordFrequency *wordFrequencyArray, int numWords) {
    int i;

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencyArray[i].word, wordFrequencyArray[i].frequency);
    }
}