//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node_t {
    char *word;
    int count;
    struct node_t *next;
} node_t;

node_t *create_node(char *word) {
    node_t *new_node = (node_t *)malloc(sizeof(node_t));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = NULL;
    return new_node;
}

void insert_node(node_t **head, char *word) {
    node_t *new_node = create_node(word);
    if (*head == NULL) {
        *head = new_node;
    } else {
        new_node->next = *head;
        *head = new_node;
    }
}

void count_words(node_t **head, char *text) {
    char *token = strtok(text, " ");
    while (token != NULL) {
        node_t *curr = *head;
        int found = 0;
        while (curr != NULL) {
            if (strcmp(curr->word, token) == 0) {
                curr->count++;
                found = 1;
                break;
            }
            curr = curr->next;
        }
        if (!found) {
            insert_node(head, token);
        }
        token = strtok(NULL, " ");
    }
}

void print_words(node_t *head) {
    node_t *curr = head;
    while (curr != NULL) {
        printf("%s: %d\n", curr->word, curr->count);
        curr = curr->next;
    }
}

void free_list(node_t *head) {
    node_t *curr = head;
    while (curr != NULL) {
        node_t *next = curr->next;
        free(curr->word);
        free(curr);
        curr = next;
    }
}

int main() {
    node_t *head = NULL;
    char text[] = "To be or not to be, that is the question.";
    count_words(&head, text);
    print_words(head);
    free_list(head);
    return 0;
}