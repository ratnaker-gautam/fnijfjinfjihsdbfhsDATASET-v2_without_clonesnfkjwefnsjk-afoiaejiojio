//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: grateful
// The Grateful Compression Algorithm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRATITUDE 10

typedef struct gratitude_node {
    char *word;
    int frequency;
    struct gratitude_node *next;
} gratitude_node_t;

gratitude_node_t *gratitude_tree;

void init_gratitude_tree(void) {
    gratitude_tree = NULL;
}

void add_word_to_gratitude_tree(char *word) {
    gratitude_node_t *new_node = (gratitude_node_t *) malloc(sizeof(gratitude_node_t));
    new_node->word = word;
    new_node->frequency = 1;
    new_node->next = NULL;

    if (gratitude_tree == NULL) {
        gratitude_tree = new_node;
    } else {
        gratitude_node_t *current = gratitude_tree;
        while (current->next != NULL) {
            if (strcmp(current->word, new_node->word) > 0) {
                break;
            }
            current = current->next;
        }
        new_node->next = current->next;
        current->next = new_node;
    }
}

void print_gratitude_tree(void) {
    gratitude_node_t *current = gratitude_tree;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->frequency);
        current = current->next;
    }
}

int main(void) {
    init_gratitude_tree();

    add_word_to_gratitude_tree("hello");
    add_word_to_gratitude_tree("world");
    add_word_to_gratitude_tree("hello");
    add_word_to_gratitude_tree("hello");
    add_word_to_gratitude_tree("world");

    print_gratitude_tree();

    return 0;
}