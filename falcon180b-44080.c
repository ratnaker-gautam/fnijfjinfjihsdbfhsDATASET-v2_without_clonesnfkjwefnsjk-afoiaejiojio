//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LEN 100
#define MAX_INDEX_LEN 1000

typedef struct {
    char* word;
    int count;
    int index;
} Word;

typedef struct {
    Word* words;
    int num_words;
} Index;

void init_index(Index* index) {
    index->num_words = 0;
    index->words = (Word*)malloc(MAX_WORDS * sizeof(Word));
}

void add_word(Index* index, char* word) {
    int i;
    for (i = 0; i < index->num_words; i++) {
        if (strcmp(index->words[i].word, word) == 0) {
            index->words[i].count++;
            return;
        }
    }
    if (index->num_words >= MAX_WORDS) {
        printf("Index is full!\n");
        return;
    }
    index->words[index->num_words] = (Word){.word = word,.count = 1,.index = -1};
    index->num_words++;
}

void build_index(Index* index, char* text) {
    char* word = strtok(text, ",.?!;:");
    while (word!= NULL) {
        add_word(index, word);
        word = strtok(NULL, ",.?!;:");
    }
}

void free_index(Index* index) {
    free(index->words);
}

void print_index(Index* index) {
    int i;
    for (i = 0; i < index->num_words; i++) {
        printf("%s: %d\n", index->words[i].word, index->words[i].count);
    }
}

int main() {
    char* text = "The quick brown fox jumps over the lazy dog. ";
    Index index;
    init_index(&index);
    build_index(&index, text);
    print_index(&index);
    free_index(&index);
    return 0;
}