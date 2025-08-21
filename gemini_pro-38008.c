//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node for a linked list of words
struct node {
    char *word;
    int count;
    struct node *next;
};

// Create a new node
struct node *create_node(char *word) {
    struct node *new_node = malloc(sizeof(struct node));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = NULL;
    return new_node;
}

// Insert a word into a linked list, incrementing its count if it already exists
void insert_word(struct node **head, char *word) {
    struct node *current = *head;
    while (current != NULL) {
        if (strcmp(current->word, word) == 0) {
            current->count++;
            return;
        }
        current = current->next;
    }
    struct node *new_node = create_node(word);
    new_node->next = *head;
    *head = new_node;
}

// Print the linked list of words and their counts
void print_list(struct node *head) {
    struct node *current = head;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }
}

// Free the linked list of words
void free_list(struct node *head) {
    struct node *current = head;
    while (current != NULL) {
        struct node *next = current->next;
        free(current->word);
        free(current);
        current = next;
    }
}

// Main function
int main() {
    struct node *head = NULL;
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    // Read lines from stdin until EOF
    while ((read = getline(&line, &len, stdin)) != -1) {
        // Tokenize the line into words and insert each word into the linked list
        char *word = strtok(line, " ");
        while (word != NULL) {
            insert_word(&head, word);
            word = strtok(NULL, " ");
        }
    }

    // Print the linked list of words and their counts
    print_list(head);

    // Free the linked list of words
    free_list(head);

    return 0;
}