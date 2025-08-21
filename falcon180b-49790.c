//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 50
#define MAX_INDEX_SIZE 1000

struct word_index {
    char word[MAX_WORD_LEN];
    int count;
};

struct index_entry {
    int index;
    struct word_index *word_index;
};

struct index {
    struct index_entry *entries;
    int num_entries;
    int num_words;
};

void init_index(struct index *index) {
    index->entries = (struct index_entry *)malloc(MAX_INDEX_SIZE * sizeof(struct index_entry));
    index->num_entries = 0;
    index->num_words = 0;
}

void add_word(struct index *index, char *word) {
    int len = strlen(word);
    if (len > MAX_WORD_LEN) {
        len = MAX_WORD_LEN;
    }
    struct word_index *word_index = (struct word_index *)malloc(sizeof(struct word_index));
    strncpy(word_index->word, word, len);
    word_index->word[len] = '\0';
    word_index->count = 1;
    int index_pos = index->num_entries;
    index->entries[index_pos].index = index_pos;
    index->entries[index_pos].word_index = word_index;
    index->num_entries++;
    index->num_words++;
}

void print_index(struct index *index) {
    printf("Index:\n");
    for (int i = 0; i < index->num_entries; i++) {
        struct word_index *word_index = index->entries[i].word_index;
        printf("%s: %d\n", word_index->word, word_index->count);
    }
}

int main() {
    char text[MAX_WORDS][MAX_WORD_LEN];
    int num_words = 0;
    char word[MAX_WORD_LEN];
    printf("Enter text:\n");
    while (fgets(word, MAX_WORD_LEN, stdin)!= NULL) {
        strcpy(text[num_words], word);
        num_words++;
    }
    struct index index;
    init_index(&index);
    for (int i = 0; i < num_words; i++) {
        add_word(&index, text[i]);
    }
    print_index(&index);
    free(index.entries);
    return 0;
}