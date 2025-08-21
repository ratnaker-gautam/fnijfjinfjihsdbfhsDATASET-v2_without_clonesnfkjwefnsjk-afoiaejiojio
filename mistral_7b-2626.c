//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 50
#define TABLE_SIZE 26

typedef struct node {
    char word[MAX_WORD_LEN + 1];
    int count;
} node;

node table[TABLE_SIZE];

int hash(char c) {
    return isalpha(c) - 'a';
}

int find_slot(char *word) {
    int index = hash(word[0]);
    int i;

    for (i = 0; i < TABLE_SIZE; ++i) {
        if (table[i].count == 0) {
            strcpy(table[i].word, word);
            return i;
        }
        if (strcmp(table[i].word, word) == 0) {
            ++table[i].count;
            return i;
        }
    }

    for (i = 0; i < TABLE_SIZE; ++i) {
        if (table[i].count == 0) {
            strcpy(table[i].word, word);
            table[i].count = 1;
            return i;
        }
    }

    for (i = 0; i < TABLE_SIZE; ++i) {
        if (strcmp(table[i].word, word) > 0) {
            int j;

            for (j = i; j > 0; --j) {
                strcpy(table[j + 1].word, table[j].word);
                table[j + 1].count = table[j].count;
            }

            strcpy(table[j].word, word);
            table[j].count = 1;
            return j;
        }
    }

    // table is full
    fprintf(stderr, "Table is full\n");
    exit(EXIT_FAILURE);
}

int main() {
    char line[1024];
    char *token;
    int i;

    for (i = 0; i < TABLE_SIZE; ++i) {
        table[i].count = 0;
    }

    while (fgets(line, sizeof line, stdin)) {
        token = strtok(line, " ,.;:!?()[]{}<>") ;
        while (token != NULL) {
            int slot = find_slot(token);
            ++table[slot].count;
            token = strtok(NULL, " ,.;:!?()[]{}<>") ;
        }
    }

    for (i = 0; i < TABLE_SIZE; ++i) {
        if (table[i].count > 0) {
            printf("%s : %d\n", table[i].word, table[i].count);
        }
    }

    return EXIT_SUCCESS;
}