//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct Index {
    struct Word *words[MAX_WORDS];
    int size;
};

void initIndex(struct Index *index) {
    index->size = 0;
    memset(index->words, 0, sizeof(index->words));
}

int compareWords(const void *a, const void *b) {
    struct Word *word1 = *(struct Word **)a;
    struct Word *word2 = *(struct Word **)b;

    return strcmp(word1->word, word2->word);
}

void addWord(struct Index *index, char *word) {
    int i;

    for (i = 0; i < index->size; i++) {
        if (strcmp(index->words[i]->word, word) == 0) {
            index->words[i]->count++;
            return;
        }
    }

    if (index->size >= MAX_WORDS) {
        printf("Error: Index is full.\n");
        exit(1);
    }

    struct Word *newWord = malloc(sizeof(struct Word));
    strcpy(newWord->word, word);
    newWord->count = 1;

    qsort(index->words, index->size, sizeof(struct Word *), compareWords);

    index->words[index->size] = newWord;
    index->size++;
}

void printIndex(struct Index *index) {
    int i;

    for (i = 0; i < index->size; i++) {
        printf("%s: %d\n", index->words[i]->word, index->words[i]->count);
    }
}

int main() {
    FILE *file;
    char word[MAX_WORD_LENGTH];
    struct Index index;

    initIndex(&index);

    file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fscanf(file, "%s", word)!= EOF) {
        addWord(&index, word);
    }

    fclose(file);

    printIndex(&index);

    return 0;
}
//