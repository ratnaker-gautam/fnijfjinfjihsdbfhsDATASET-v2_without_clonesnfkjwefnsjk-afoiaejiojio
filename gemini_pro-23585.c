//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char *word;
    int count;
    struct node *next;
} node_t;

node_t *create_node(char *word) {
    node_t *new_node = (node_t *)malloc(sizeof(node_t));
    new_node->word = (char *)malloc(strlen(word) + 1);
    strcpy(new_node->word, word);
    new_node->count = 1;
    new_node->next = NULL;
    return new_node;
}

void insert_node(node_t **head, char *word) {
    node_t *new_node = create_node(word);
    if (*head == NULL) {
        *head = new_node;
    } else {
        node_t *current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

int find_node(node_t *head, char *word) {
    while (head != NULL) {
        if (strcmp(head->word, word) == 0) {
            return head->count;
        }
        head = head->next;
    }
    return 0;
}

void print_list(node_t *head) {
    while (head != NULL) {
        printf("%s: %d\n", head->word, head->count);
        head = head->next;
    }
}

void free_list(node_t *head) {
    while (head != NULL) {
        node_t *next = head->next;
        free(head->word);
        free(head);
        head = next;
    }
}

int main() {
    node_t *head = NULL;
    char *text = "This is a text with some words that are repeated and some that are not";
    char *words[] = {
        "This",
        "is",
        "a",
        "text",
        "with",
        "some",
        "words",
        "that",
        "are",
        "repeated",
        "and",
        "some",
        "that",
        "are",
        "not"
    };
    int num_words = sizeof(words) / sizeof(char *);

    for (int i = 0; i < num_words; i++) {
        insert_node(&head, words[i]);
    }

    print_list(head);

    printf("\n");

    char *word = "some";
    int count = find_node(head, word);
    printf("The word '%s' appears %d times in the text.\n", word, count);

    free_list(head);

    return 0;
}