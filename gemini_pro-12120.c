//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _node_ {
    char *word;
    int count;
    struct _node_ *next;
} node;

node *create_node(char *word) {
    node *new_node = malloc(sizeof(node));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = NULL;
    return new_node;
}

void insert_node(node **head, char *word) {
    if (*head == NULL) {
        *head = create_node(word);
    } else {
        node *current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = create_node(word);
    }
}

void count_words(node **head, char *text) {
    char *token = strtok(text, " ");
    while (token != NULL) {
        node *current = *head;
        while (current != NULL) {
            if (strcmp(current->word, token) == 0) {
                current->count++;
                break;
            }
            current = current->next;
        }
        if (current == NULL) {
            insert_node(head, token);
        }
        token = strtok(NULL, " ");
    }
}

void print_results(node *head) {
    node *current = head;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }
}

void destroy_list(node *head) {
    if (head == NULL) {
        return;
    }
    destroy_list(head->next);
    free(head->word);
    free(head);
}

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog.";
    node *head = NULL;
    count_words(&head, text);
    print_results(head);
    destroy_list(head);
    return 0;
}