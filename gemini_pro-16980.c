//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char *word;
    int count;
    struct node *next;
} node_t;

node_t *head = NULL;

void add_word(char *word) {
    node_t *new_node = malloc(sizeof(node_t));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = head;
    head = new_node;
}

void count_words(char *text) {
    char *word = strtok(text, " ");
    while (word != NULL) {
        node_t *current = head;
        while (current != NULL) {
            if (strcmp(current->word, word) == 0) {
                current->count++;
                break;
            }
            current = current->next;
        }
        if (current == NULL) {
            add_word(word);
        }
        word = strtok(NULL, " ");
    }
}

void print_words() {
    node_t *current = head;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }
}

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog";
    count_words(text);
    print_words();
    return 0;
}