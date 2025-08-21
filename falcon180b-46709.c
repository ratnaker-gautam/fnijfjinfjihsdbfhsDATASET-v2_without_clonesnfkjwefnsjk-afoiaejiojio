//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int numWords;
} Index;

void initIndex(Index *index) {
    index->numWords = 0;
}

void addWord(Index *index, char *word) {
    int i;
    for (i = 0; i < index->numWords; i++) {
        if (strcmp(index->words[i].word, word) == 0) {
            index->words[i].count++;
            return;
        }
    }
    if (index->numWords >= MAX_WORDS) {
        printf("Error: index is full\n");
        return;
    }
    strcpy(index->words[index->numWords].word, word);
    index->words[index->numWords].count = 1;
    index->numWords++;
}

void printIndex(Index *index) {
    int i;
    for (i = 0; i < index->numWords; i++) {
        printf("%s: %d\n", index->words[i].word, index->words[i].count);
    }
}

void searchIndex(Index *index, char *word) {
    int i;
    for (i = 0; i < index->numWords; i++) {
        if (strcmp(index->words[i].word, word) == 0) {
            printf("%s: %d\n", index->words[i].word, index->words[i].count);
            return;
        }
    }
    printf("Not found\n");
}

int main() {
    Index index;
    initIndex(&index);
    char word[MAX_WORD_LENGTH];
    while (1) {
        printf("Enter a word: ");
        scanf("%s", word);
        addWord(&index, word);
    }
    return 0;
}