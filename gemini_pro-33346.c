//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define HASHSIZE 1024

typedef struct node {
    char *word;
    int count;
    struct node *next;
} node;

node *hashtable[HASHSIZE];

unsigned int hash(const char *word) {
    unsigned int h = 0;
    for (int i = 0; word[i] != '\0'; i++) {
        h = h * 31 + tolower(word[i]);
    }
    return h % HASHSIZE;
}

void insert(const char *word) {
    unsigned int h = hash(word);
    node *new_node = malloc(sizeof(node));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = hashtable[h];
    hashtable[h] = new_node;
}

int get_count(const char *word) {
    unsigned int h = hash(word);
    node *current = hashtable[h];
    while (current != NULL) {
        if (strcmp(current->word, word) == 0) {
            return current->count;
        }
        current = current->next;
    }
    return 0;
}

void print_hashtable() {
    for (int i = 0; i < HASHSIZE; i++) {
        node *current = hashtable[i];
        while (current != NULL) {
            printf("%s: %d\n", current->word, current->count);
            current = current->next;
        }
    }
}

int main() {
    char *text = "The quick brown fox jumped over the lazy dog. The quick brown fox jumped over the lazy dog.";
    char *words = strtok(text, " ,.-?!");
    while (words != NULL) {
        insert(words);
        words = strtok(NULL, " ,.-?!");
    }
    print_hashtable();
    return 0;
}