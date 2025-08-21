//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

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

void count_words(char *str) {
    char *word = strtok(str, " ,.-!?"),
         *prev_word = NULL;
    while (word) {
        if (strcmp(word, prev_word) != 0) {
            add_word(word);
            prev_word = word;
        }
        else {
            head->count++;
        }
        word = strtok(NULL, " ,.-!?");
    }
}

void print_word_counts() {
    node_t *current = head;
    while (current) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }
}

int main() {
    char str[] = "The quick brown fox jumps over the lazy dog.";
    count_words(str);
    print_word_counts();
    return 0;
}