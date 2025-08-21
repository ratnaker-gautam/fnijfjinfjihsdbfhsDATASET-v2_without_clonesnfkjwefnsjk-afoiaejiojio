//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 1000000
#define HASH_TABLE_SIZE 500000

typedef struct {
    char *word;
    int count;
} Word;

Word *word_table;

void init_table() {
    word_table = (Word *) malloc(MAX_WORDS * sizeof(Word));
    memset(word_table, 0, MAX_WORDS * sizeof(Word));
}

int hash(char *word) {
    unsigned int hash = 0;
    int i = 0;
    while (word[i]) {
        hash = (hash * 31) ^ tolower(word[i]);
        i++;
    }
    return hash % HASH_TABLE_SIZE;
}

void insert_word(char *word) {
    int index = hash(word);
    while (word_table[index].word!= NULL) {
        if (strcmp(word_table[index].word, word) == 0) {
            word_table[index].count++;
            return;
        }
        index = (index + 1) % HASH_TABLE_SIZE;
    }
    word_table[index].word = strdup(word);
    word_table[index].count = 1;
}

void print_word_table() {
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        if (word_table[i].word!= NULL) {
            printf("%s: %d\n", word_table[i].word, word_table[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    init_table();
    char *text = argv[1];
    char *word = strtok(text, ",.?!;:");
    while (word!= NULL) {
        insert_word(word);
        word = strtok(NULL, ",.?!;:");
    }
    print_word_table();
    return 0;
}