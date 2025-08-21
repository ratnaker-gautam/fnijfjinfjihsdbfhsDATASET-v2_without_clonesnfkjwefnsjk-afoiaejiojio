//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    WordFrequency* wordA = (WordFrequency*)a;
    WordFrequency* wordB = (WordFrequency*)b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    char line[10000];
    char* word = strtok(line, ",\n");
    int numWords = 0;
    WordFrequency* words = malloc(MAX_WORDS * sizeof(WordFrequency));
    memset(words, 0, MAX_WORDS * sizeof(WordFrequency));

    while (word!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: too many words in input file.\n");
            exit(1);
        }

        int wordLength = strlen(word);
        if (wordLength > MAX_WORD_LENGTH) {
            printf("Error: word is too long.\n");
            exit(1);
        }

        strcpy(words[numWords].word, word);
        words[numWords].frequency = 1;
        numWords++;

        word = strtok(NULL, ",\n");
    }

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s %d\n", words[i].word, words[i].frequency);
    }

    free(words);
    fclose(inputFile);
    return 0;
}