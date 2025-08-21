//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void addWord(WordFrequency* wordFrequencyArray, int size, char* word) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(wordFrequencyArray[i].word, word) == 0) {
            wordFrequencyArray[i].frequency++;
            return;
        }
    }
    if (size >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(wordFrequencyArray[size].word, word);
    wordFrequencyArray[size].frequency = 1;
    size++;
}

void printWordFrequency(WordFrequency* wordFrequencyArray, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%s: %d\n", wordFrequencyArray[i].word, wordFrequencyArray[i].frequency);
    }
}

int main() {
    FILE* file;
    char ch;
    char word[MAX_WORD_LENGTH];
    WordFrequency wordFrequencyArray[MAX_WORDS];
    int size = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Input file not found.\n");
        exit(1);
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            strcat(word, tolower(ch));
        } else if (strlen(word) > 0) {
            addWord(wordFrequencyArray, size, word);
            memset(word, 0, strlen(word));
        }
    }

    if (strlen(word) > 0) {
        addWord(wordFrequencyArray, size, word);
    }

    fclose(file);

    printWordFrequency(wordFrequencyArray, size);

    return 0;
}