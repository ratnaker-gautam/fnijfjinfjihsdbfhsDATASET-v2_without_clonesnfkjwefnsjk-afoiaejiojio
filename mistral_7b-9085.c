//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define TABLE_SIZE 10001

typedef struct HashNode {
    char *word;
    int count;
    struct HashNode *next;
} HashNode;

HashNode *hash_table[TABLE_SIZE];

int hash_func(char *str) {
    int hash = 0;
    for (int i = 0; str[i]; i++) {
        hash += tolower(str[i]);
    }
    return hash % TABLE_SIZE;
}

void add_word(char *word) {
    int index = hash_func(word);
    HashNode *new_node = (HashNode *)calloc(1, sizeof(HashNode));
    new_node->word = strdup(word);
    new_node->count = 1;

    if (!hash_table[index]) {
        hash_table[index] = new_node;
    } else {
        HashNode *current = hash_table[index];
        while (current->next) {
            current = current->next;
        }
        current->next = new_node;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    char line[1024];
    char *token;

    while (fgets(line, sizeof(line), file)) {
        token = strtok(line, " \t\n\r.,;:!?");
        while (token) {
            add_word(token);
            token = strtok(NULL, " \t\n\r.,;:!?");
        }
    }

    fclose(file);

    printf("Word frequencies:\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (hash_table[i]) {
            HashNode *current = hash_table[i];
            printf("%s: %d\n", current->word, current->count);
            free(current->word);
            free(current);
        }
    }

    return 0;
}