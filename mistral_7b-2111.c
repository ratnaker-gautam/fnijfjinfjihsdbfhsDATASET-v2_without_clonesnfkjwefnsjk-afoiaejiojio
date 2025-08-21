//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define TABLE_SIZE 101
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void init_table(Word table[TABLE_SIZE]) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i].count = 0;
    }
}

int hash_func(const char *word) {
    int hash = 0;
    for (int i = 0; i < strlen(word) && i < WORD_LENGTH; i++) {
        hash += tolower(word[i]) * (i + 1);
    }
    return (hash % TABLE_SIZE + TABLE_SIZE) % TABLE_SIZE;
}

bool add_word(Word table[TABLE_SIZE], const char *word) {
    int index = hash_func(word);
    if (table[index].count == 0) {
        strcpy(table[index].word, word);
        table[index].count = 1;
        return true;
    }
    table[index].count++;
    return false;
}

void print_table(Word table[TABLE_SIZE]) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i].count > 0) {
            printf("%s: %d\n", table[i].word, table[i].count);
        }
    }
}

int main() {
    Word word_table[TABLE_SIZE];
    char input_str[1000];
    char *token;
    init_table(word_table);
    fgets(input_str, sizeof(input_str), stdin);
    token = strtok(input_str, " \t.,!?");
    while (token != NULL) {
        add_word(word_table, token);
        token = strtok(NULL, " \t.,!?");
    }
    print_table(word_table);
    return 0;
}