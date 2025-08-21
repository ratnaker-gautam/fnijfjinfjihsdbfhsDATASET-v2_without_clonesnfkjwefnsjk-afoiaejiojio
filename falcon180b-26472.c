//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int numWords;
} Index;

void initIndex(Index *index) {
    memset(index, 0, sizeof(Index));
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
        printf("Error: Index is full\n");
        exit(1);
    }
    strncpy(index->words[index->numWords].word, word, MAX_WORD_LEN);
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
    char word[MAX_WORD_LEN];
    while (fgets(word, MAX_WORD_LEN, stdin)!= NULL) {
        int len = strlen(word);
        if (len > 0 && isalpha(word[0])) {
            word[len - 1] = '\0';
            addWord(&index, word);
        }
    }
    printIndex(&index);
    char searchWord[MAX_WORD_LEN];
    printf("Enter a word to search: ");
    fgets(searchWord, MAX_WORD_LEN, stdin);
    searchIndex(&index, searchWord);
    return 0;
}