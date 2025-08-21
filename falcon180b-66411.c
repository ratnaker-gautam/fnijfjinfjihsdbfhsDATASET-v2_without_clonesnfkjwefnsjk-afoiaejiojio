//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initWordCounts(WordCount *wordCounts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        wordCounts[i].count = 0;
        strcpy(wordCounts[i].word, "");
    }
}

void updateWordCounts(WordCount *wordCounts, char *word) {
    int index = hash(word);
    if (index >= 0 && index < MAX_WORDS) {
        WordCount *currentWord = &wordCounts[index];
        if (strcmp(currentWord->word, word) == 0) {
            currentWord->count++;
        } else {
            strcpy(currentWord->word, word);
            currentWord->count = 1;
        }
    }
}

int hash(char *word) {
    int hash = 0;
    for (int i = 0; i < strlen(word); i++) {
        hash += (int)word[i];
    }
    return hash % MAX_WORDS;
}

void printWordCounts(WordCount *wordCounts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main() {
    FILE *inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    WordCount wordCounts[MAX_WORDS];
    initWordCounts(wordCounts);

    char word[MAX_WORD_LENGTH];
    while (fscanf(inputFile, "%s", word)!= EOF) {
        updateWordCounts(wordCounts, word);
    }

    fclose(inputFile);

    printWordCounts(wordCounts);

    return 0;
}