//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char *word;
    int count;
    struct node *next;
} node_t;

node_t *create_node(char *word) {
    node_t *node = malloc(sizeof(node_t));
    node->word = strdup(word);
    node->count = 1;
    node->next = NULL;
    return node;
}

void insert_node(node_t **head, char *word) {
    node_t *current = *head;
    node_t *previous = NULL;

    while (current != NULL) {
        if (strcmp(current->word, word) == 0) {
            current->count++;
            return;
        } else if (strcmp(current->word, word) > 0) {
            break;
        }
        previous = current;
        current = current->next;
    }

    node_t *new_node = create_node(word);

    if (previous == NULL) {
        *head = new_node;
    } else {
        previous->next = new_node;
    }
    new_node->next = current;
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

    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        char *word = strtok(buffer, " \n\t\r");
        while (word != NULL) {
            insert_node(&head, word);
            word = strtok(NULL, " \n\t\r");
        }
    }

    fclose(file);

    print_list(head);

    free_list(head);

    return EXIT_SUCCESS;
}