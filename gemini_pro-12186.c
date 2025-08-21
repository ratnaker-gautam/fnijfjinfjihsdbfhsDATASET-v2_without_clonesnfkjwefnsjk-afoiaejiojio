//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define HASHTABLE_SIZE 100000
#define MAX_WORD_LENGTH 100

typedef struct node {
    char word[MAX_WORD_LENGTH];
    int count;
    struct node *next;
} node_t;

node_t *hashtable[HASHTABLE_SIZE];

int hash(char *word) {
    int h = 0;
    for (int i = 0; word[i] != '\0'; i++) {
        h = (h * 31 + word[i]) % HASHTABLE_SIZE;
    }
    return h;
}

node_t *create_node(char *word) {
    node_t *new_node = (node_t *)malloc(sizeof(node_t));
    strcpy(new_node->word, word);
    new_node->count = 1;
    new_node->next = NULL;
    return new_node;
}

void insert_word(char *word) {
    int h = hash(word);
    node_t *node = hashtable[h];
    while (node != NULL) {
        if (strcmp(node->word, word) == 0) {
            node->count++;
            return;
        }
        node = node->next;
    }
    node_t *new_node = create_node(word);
    new_node->next = hashtable[h];
    hashtable[h] = new_node;
}

void print_word_frequency() {
    for (int i = 0; i < HASHTABLE_SIZE; i++) {
        node_t *node = hashtable[i];
        while (node != NULL) {
            printf("%s: %d\n", node->word, node->count);
            node = node->next;
        }
    }
}

int main() {
    char *text = "This is a sample text to demonstrate the word frequency counter. This text contains multiple occurrences of common words such as 'this', 'is', 'a', 'the', etc. We will use a hash table to store the word frequencies.";

    char *token = strtok(text, " ,.");
    while (token != NULL) {
        for (int i = 0; token[i] != '\0'; i++) {
            token[i] = tolower(token[i]);
        }
        insert_word(token);
        token = strtok(NULL, " ,.");
    }

    print_word_frequency();

    return 0;
}