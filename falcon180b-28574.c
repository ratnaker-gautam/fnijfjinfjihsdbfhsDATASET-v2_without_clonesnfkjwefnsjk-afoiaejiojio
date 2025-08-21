//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000
#define MAX_WORDS 100

typedef struct {
    char word[MAX_SIZE];
    int count;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int size;
} Index;

void init_index(Index *index) {
    index->size = 0;
}

int add_word(Index *index, char *word) {
    Word *new_word = &index->words[index->size];

    strcpy(new_word->word, word);
    new_word->count = 1;

    index->size++;

    return 0;
}

int add_document(Index *index, char *document) {
    char *word;
    char *token;

    word = strtok(document, ",.?!:;\"'()[]{}<>");

    while (word!= NULL) {
        token = strtok(word, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789");

        while (token!= NULL) {
            add_word(index, token);
            token = strtok(NULL, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789");
        }

        word = strtok(NULL, ",.?!:;\"'()[]{}<>");
    }

    return 0;
}

int search_index(Index *index, char *query) {
    int i, j, k;
    int total_matches = 0;
    Word *word;

    for (i = 0; i < index->size; i++) {
        word = &index->words[i];

        if (strcasecmp(query, word->word) == 0) {
            printf("Match found: %s\n", word->word);
            total_matches++;
        }
    }

    return total_matches;
}

int main() {
    Index index;
    init_index(&index);

    add_document(&index, "The quick brown fox jumps over the lazy dog.");
    add_document(&index, "The lazy dog jumps over the quick brown fox.");

    int matches = search_index(&index, "fox");
    printf("Total matches: %d\n", matches);

    return 0;
}