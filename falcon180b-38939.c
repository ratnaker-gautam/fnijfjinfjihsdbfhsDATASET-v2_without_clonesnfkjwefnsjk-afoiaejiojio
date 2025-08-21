//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_NUM_WORDS];
    int numWords;
} Index;

void initIndex(Index *index) {
    index->numWords = 0;
}

void addWord(Index *index, char *word) {
    WordCount *existingWord = NULL;
    for (int i = 0; i < index->numWords; i++) {
        if (strcmp(index->words[i].word, word) == 0) {
            existingWord = &index->words[i];
            break;
        }
    }
    if (existingWord == NULL) {
        if (index->numWords >= MAX_NUM_WORDS) {
            printf("Error: Index is full!\n");
            return;
        }
        strcpy(index->words[index->numWords].word, word);
        index->words[index->numWords].count = 1;
        index->numWords++;
    } else {
        existingWord->count++;
    }
}

void printIndex(Index *index) {
    for (int i = 0; i < index->numWords; i++) {
        printf("%s: %d\n", index->words[i].word, index->words[i].count);
    }
}

int main() {
    Index index;
    initIndex(&index);
    char input[MAX_WORD_LENGTH];
    while (scanf("%s", input) == 1) {
        addWord(&index, input);
    }
    printIndex(&index);
    return 0;
}