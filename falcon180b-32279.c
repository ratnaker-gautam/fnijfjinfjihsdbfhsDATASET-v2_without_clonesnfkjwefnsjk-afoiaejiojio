//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
    int *index;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int numWords;
} Index;

int compareWords(const void *a, const void *b) {
    const Word *w1 = (const Word *)a;
    const Word *w2 = (const Word *)b;
    return strcmp(w1->word, w2->word);
}

int searchWord(const Index *index, const char *word) {
    int i = 0;
    while (i < index->numWords) {
        if (strcmp(index->words[i].word, word) == 0) {
            return i;
        }
        i++;
    }
    return -1;
}

void createIndex(Index *index) {
    index->numWords = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        index->words[i].word[0] = '\0';
        index->words[i].count = 0;
        index->words[i].index = NULL;
    }
}

void addWord(Index *index, const char *word) {
    int wordIndex = searchWord(index, word);
    if (wordIndex == -1) {
        wordIndex = index->numWords;
        index->numWords++;
        strcpy(index->words[wordIndex].word, word);
        index->words[wordIndex].count = 1;
        index->words[wordIndex].index = (int *)malloc(sizeof(int));
        index->words[wordIndex].index[0] = 0;
    } else {
        index->words[wordIndex].count++;
    }
}

void printIndex(const Index *index) {
    for (int i = 0; i < index->numWords; i++) {
        printf("%s (%d)\n", index->words[i].word, index->words[i].count);
    }
}

int main() {
    Index index;
    createIndex(&index);

    FILE *fp = fopen("input.txt", "r");
    char word[MAX_WORD_LEN];
    while (fscanf(fp, "%s", word)!= EOF) {
        addWord(&index, word);
    }
    fclose(fp);

    printf("Index:\n");
    printIndex(&index);

    return 0;
}