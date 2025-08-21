//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: paranoid
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define INIT_CAPACITY 100
#define GROWTH_FACTOR 2
#define MAX_WORD_LEN 100

struct WordNode {
    char *word;
    int count;
    struct WordNode *next;
};

struct WordTable {
    struct WordNode **table;
    int capacity;
    int count;
};

struct WordTable *create_word_table() {
    struct WordTable *table = malloc(sizeof(struct WordTable));
    table->table = malloc(sizeof(struct WordNode *) * INIT_CAPACITY);
    table->capacity = INIT_CAPACITY;
    table->count = 0;
    for (int i = 0; i < INIT_CAPACITY; i++) {
        table->table[i] = NULL;
    }
    return table;
}

void destroy_word_table(struct WordTable *table) {
    for (int i = 0; i < table->capacity; i++) {
        struct WordNode *node = table->table[i];
        while (node != NULL) {
            struct WordNode *next = node->next;
            free(node->word);
            free(node);
            node = next;
        }
    }
    free(table->table);
    free(table);
}

struct WordNode *create_word_node(char *word) {
    struct WordNode *node = malloc(sizeof(struct WordNode));
    node->word = malloc(strlen(word) + 1);
    strcpy(node->word, word);
    node->count = 1;
    node->next = NULL;
    return node;
}

void destroy_word_node(struct WordNode *node) {
    free(node->word);
    free(node);
}

void insert_word(struct WordTable *table, char *word) {
    int index = hash(word) % table->capacity;
    struct WordNode *node = table->table[index];

    while (node != NULL) {
        if (strcmp(node->word, word) == 0) {
            node->count++;
            return;
        }
        node = node->next;
    }

    struct WordNode *new_node = create_word_node(word);
    new_node->next = table->table[index];
    table->table[index] = new_node;
    table->count++;

    if (table->count >= table->capacity * GROWTH_FACTOR) {
        resize_table(table);
    }
}

void resize_table(struct WordTable *table) {
    int new_capacity = table->capacity * GROWTH_FACTOR;
    struct WordNode **new_table = malloc(sizeof(struct WordNode *) * new_capacity);
    for (int i = 0; i < new_capacity; i++) {
        new_table[i] = NULL;
    }

    for (int i = 0; i < table->capacity; i++) {
        struct WordNode *node = table->table[i];
        while (node != NULL) {
            int index = hash(node->word) % new_capacity;
            struct WordNode *new_node = create_word_node(node->word);
            new_node->next = new_table[index];
            new_table[index] = new_node;
            node = node->next;
        }
    }

    free(table->table);
    table->table = new_table;
    table->capacity = new_capacity;
}

int hash(char *word) {
    int hash = 0;
    for (int i = 0; word[i] != '\0'; i++) {
        hash = hash * 31 + word[i];
    }
    return hash;
}

int main() {
    struct WordTable *table = create_word_table();

    char buffer[MAX_WORD_LEN + 1];
    while (scanf("%s", buffer) != EOF) {
        insert_word(table, buffer);
    }

    for (int i = 0; i < table->capacity; i++) {
        struct WordNode *node = table->table[i];
        while (node != NULL) {
            printf("%s: %d\n", node->word, node->count);
            node = node->next;
        }
    }

    destroy_word_table(table);
    return 0;
}