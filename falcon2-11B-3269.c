//Falcon2-11B DATASET v1.0 Category: Spell checking ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_HASH_SIZE 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} HashTable;

HashTable hash_table[MAX_HASH_SIZE];

void init_hash_table() {
    int i;
    for (i = 0; i < MAX_HASH_SIZE; i++) {
        hash_table[i].word[0] = '\0';
        hash_table[i].count = 0;
    }
}

int hash_function(const char *word) {
    int hash_value = 0;
    for (int i = 0; word[i]; i++) {
        hash_value += word[i];
    }
    return hash_value % MAX_HASH_SIZE;
}

void add_word(const char *word) {
    int index = hash_function(word);
    if (hash_table[index].word[0] == '\0') {
        strcpy(hash_table[index].word, word);
        hash_table[index].count = 1;
    } else {
        for (int i = 0; word[i]; i++) {
            if (hash_table[index].word[i] == word[i]) {
                hash_table[index].count++;
                return;
            }
        }
        strcat(hash_table[index].word, word);
        hash_table[index].count++;
    }
}

void print_word(const char *word) {
    int index = hash_function(word);
    printf("%s - %d\n", hash_table[index].word, hash_table[index].count);
}

int main() {
    init_hash_table();
    add_word("hello");
    add_word("world");
    add_word("hello");
    add_word("hello");
    add_word("world");
    add_word("world");
    add_word("hello");
    print_word("hello");
    print_word("world");
    return 0;
}