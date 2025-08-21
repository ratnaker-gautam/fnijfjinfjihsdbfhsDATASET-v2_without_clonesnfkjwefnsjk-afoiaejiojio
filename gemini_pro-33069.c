//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char *word;
    int count;
    struct node *next;
} node;

node *create_node(char *word, int count) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->word = strdup(word);
    new_node->count = count;
    new_node->next = NULL;
    return new_node;
}

void insert_node(node **head, node *new_node) {
    if (*head == NULL) {
        *head = new_node;
        return;
    }

    node *current = *head;
    while (current->next != NULL) {
        current = current->next;
    }

    current->next = new_node;
}

void print_list(node *head) {
    node *current = head;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }
}

void free_list(node *head) {
    node *current = head;
    while (current != NULL) {
        node *next = current->next;
        free(current->word);
        free(current);
        current = next;
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char buffer[1024];
    node *head = NULL;

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        char *word = strtok(buffer, " ");
        while (word != NULL) {
            node *new_node = create_node(word, 1);
            insert_node(&head, new_node);
            word = strtok(NULL, " ");
        }
    }

    fclose(fp);

    node *current = head;
    while (current != NULL) {
        node *next = current->next;
        while (next != NULL) {
            if (strcmp(current->word, next->word) == 0) {
                current->count += next->count;
                next = next->next;
            } else {
                next = next->next;
            }
        }
        current = current->next;
    }

    print_list(head);
    free_list(head);

    return EXIT_SUCCESS;
}