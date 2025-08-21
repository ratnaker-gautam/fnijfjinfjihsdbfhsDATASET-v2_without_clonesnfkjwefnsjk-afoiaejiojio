//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_WORDS];
    int numWords;
} Index;

void initIndex(Index *index) {
    index->numWords = 0;
}

int addWord(Index *index, const char *word) {
    int i;
    for (i = 0; i < index->numWords; i++) {
        if (strcmp(index->words[i].word, word) == 0) {
            index->words[i].frequency++;
            return i;
        }
    }
    if (index->numWords >= MAX_WORDS) {
        return -1;
    }
    strcpy(index->words[index->numWords].word, word);
    index->words[index->numWords].frequency = 1;
    index->numWords++;
    return index->numWords - 1;
}

int searchIndex(Index *index, const char *word) {
    int i;
    for (i = 0; i < index->numWords; i++) {
        if (strcmp(index->words[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void printIndex(Index *index) {
    int i;
    for (i = 0; i < index->numWords; i++) {
        printf("%s: %d\n", index->words[i].word, index->words[i].frequency);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    Index index;
    initIndex(&index);

    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        input[strcspn(input, "\n")] = '\0';
        int wordIndex = addWord(&index, input);
        if (wordIndex!= -1) {
            printf("Added word: %s\n", input);
        }
    }

    char searchWord[MAX_WORD_LENGTH];
    printf("Enter a word to search for: ");
    fgets(searchWord, MAX_WORD_LENGTH, stdin);
    searchWord[strcspn(searchWord, "\n")] = '\0';

    int searchResult = searchIndex(&index, searchWord);
    if (searchResult!= -1) {
        printf("Found word: %s with frequency: %d\n", index.words[searchResult].word, index.words[searchResult].frequency);
    } else {
        printf("Word not found\n");
    }

    printIndex(&index);

    return 0;
}