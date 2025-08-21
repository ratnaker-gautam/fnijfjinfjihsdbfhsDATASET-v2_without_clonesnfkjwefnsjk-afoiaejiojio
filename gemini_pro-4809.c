//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASHSIZE 1024

typedef struct Node {
    char *word;
    int count;
    struct Node *next;
} Node;

Node *hashtable[HASHSIZE];

unsigned int hash(const char *str) {
    unsigned int h = 0;
    while (*str) {
        h = (h << 5) - h + *str++;
    }
    return h;
}

Node *create_node(const char *word) {
    Node *node = malloc(sizeof(Node));
    if (!node) {
        return NULL;
    }
    node->word = strdup(word);
    if (!node->word) {
        free(node);
        return NULL;
    }
    node->count = 1;
    node->next = NULL;
    return node;
}

void insert(const char *word) {
    unsigned int h = hash(word) % HASHSIZE;
    Node *node = hashtable[h];
    while (node) {
        if (strcmp(node->word, word) == 0) {
            node->count++;
            return;
        }
        node = node->next;
    }
    node = create_node(word);
    if (!node) {
        return;
    }
    node->next = hashtable[h];
    hashtable[h] = node;
}

void print_table() {
    for (int i = 0; i < HASHSIZE; i++) {
        Node *node = hashtable[i];
        while (node) {
            printf("%s: %d\n", node->word, node->count);
            node = node->next;
        }
    }
}

void free_table() {
    for (int i = 0; i < HASHSIZE; i++) {
        Node *node = hashtable[i];
        while (node) {
            Node *next = node->next;
            free(node->word);
            free(node);
            node = next;
        }
    }
}

int main() {
    char *words[] = {
        "the", "quick", "brown", "fox", "jumps", "over", "the", "lazy", "dog"
    };
    for (int i = 0; i < sizeof(words) / sizeof(char *); i++) {
        insert(words[i]);
    }
    print_table();
    free_table();
    return 0;
}