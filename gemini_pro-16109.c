//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: dynamic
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
    new_node->next = NULL;

    if (head == NULL) {
        head = new_node;
    } else {
        node_t *current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

void count_words(char *text) {
    char *word = strtok(text, " \n\t,.?!;:");
    while (word != NULL) {
        word = tolower(word);
        add_word(word);
        word = strtok(NULL, " \n\t,.?!;:");
    }
}

void print_words() {
    node_t *current = head;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }
}

void free_list() {
    node_t *current = head;
    while (current != NULL) {
        node_t *next = current->next;
        free(current->word);
        free(current);
        current = next;
    }
    head = NULL;
}

int main() {
    char *text = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Maecenas eget lacus eget nunc tincidunt laoreet. Donec eget metus eget nibh dignissim dignissim. Sed eget lacus eget nunc tincidunt laoreet. Maecenas eget lacus eget nunc tincidunt laoreet. Donec eget metus eget nibh dignissim dignissim. Lorem ipsum dolor sit amet, consectetur adipiscing elit. Sed eget lacus eget nunc tincidunt laoreet. Maecenas eget lacus eget nunc tincidunt laoreet. Donec eget metus eget nibh dignissim dignissim. Lorem ipsum dolor sit amet, consectetur adipiscing elit. Sed eget lacus eget nunc tincidunt laoreet. Maecenas eget lacus eget nunc tincidunt laoreet. Donec eget metus eget nibh dignissim dignissim.";
    count_words(text);
    print_words();
    free_list();
    return 0;
}