//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 101
typedef struct {
    char *key;
    char *value;
    struct node *next;
} node;

node *table[TABLE_SIZE];

void create_table() {
    int i;
    for (i = 0; i < TABLE_SIZE; i++) {
        table[i] = NULL;
    }
}

node *create_node(char *key, char *value) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->key = strdup(key);
    new_node->value = strdup(value);
    new_node->next = NULL;
    return new_node;
}

void insert(char *key, char *value) {
    int index = 0;
    char hash = 0;

    for (index = 0; key[index]; index++) {
        hash = (hash << 1) ^ key[index];
    }

    node *new_node = create_node(key, value);

    if (!table[hash % TABLE_SIZE]) {
        table[hash % TABLE_SIZE] = new_node;
    } else {
        node *current = table[hash % TABLE_SIZE];
        while (current->next) {
            current = current->next;
        }
        current->next = new_node;
    }
}

char *translate(char *alien_code) {
    int index = 0;
    char hash = 0;
    node *current = NULL;

    for (index = 0; alien_code[index]; index++) {
        hash = (hash << 1) ^ alien_code[index];
    }

    current = table[hash % TABLE_SIZE];

    while (current) {
        if (strcmp(current->key, alien_code) == 0) {
            return current->value;
        }
        current = current->next;
    }

    return "Unknown Alien Code";
}

int main() {
    create_table();

    insert("01101101", "hello");
    insert("11110111", "world");
    insert("10010010", "alien");
    insert("11011001", "greeting");

    char alien_code[32];
    printf("Enter Alien Code: ");
    scanf("%s", alien_code);

    printf("Translation: %s\n", translate(alien_code));

    return 0;
}