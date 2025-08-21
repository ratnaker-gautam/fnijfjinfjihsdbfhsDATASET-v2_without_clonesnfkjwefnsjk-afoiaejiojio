//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct word_node {
    char word[MAX_WORD_LENGTH];
    int count;
    struct word_node *next;
} word_node;

word_node *create_word_node(char *word) {
    word_node *node = malloc(sizeof(word_node));
    if (node == NULL) {
        return NULL;
    }
    strcpy(node->word, word);
    node->count = 1;
    node->next = NULL;
    return node;
}

void insert_word_node(word_node **head, char *word) {
    word_node *new_node = create_word_node(word);
    if (new_node == NULL) {
        return;
    }
    if (*head == NULL) {
        *head = new_node;
        return;
    }
    word_node *current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_node;
}

void print_word_list(word_node *head) {
    word_node *current = head;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }
}

void free_word_list(word_node *head) {
    word_node *current = head;
    while (current != NULL) {
        word_node *next = current->next;
        free(current);
        current = next;
    }
}

int main() {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file\n");
        return EXIT_FAILURE;
    }
    char line[MAX_LINE_LENGTH];
    word_node *head = NULL;
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        char *word = strtok(line, " ,.-!?");
        while (word != NULL) {
            insert_word_node(&head, word);
            word = strtok(NULL, " ,.-!?");
        }
    }
    fclose(file);
    print_word_list(head);
    free_word_list(head);
    return EXIT_SUCCESS;
}