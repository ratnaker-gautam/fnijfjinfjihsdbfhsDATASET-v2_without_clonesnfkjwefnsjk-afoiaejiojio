//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Create a node for the singly linked list
typedef struct node {
    char *word;
    int count;
    struct node *next;
} node_t;

// Create a new node
node_t *create_node(char *word) {
    node_t *new_node = (node_t *)malloc(sizeof(node_t));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = NULL;
    return new_node;
}

// Insert a new node into the singly linked list
void insert_node(node_t **head, node_t *new_node) {
    if (*head == NULL) {
        *head = new_node;
        return;
    }

    node_t *current = *head;
    while (current->next != NULL) {
        current = current->next;
    }

    current->next = new_node;
}

// Search for a node in the singly linked list
node_t *search_node(node_t *head, char *word) {
    node_t *current = head;
    while (current != NULL) {
        if (strcmp(current->word, word) == 0) {
            return current;
        }
        current = current->next;
    }

    return NULL;
}

// Free the singly linked list
void free_list(node_t *head) {
    node_t *current = head;
    while (current != NULL) {
        node_t *next = current->next;
        free(current->word);
        free(current);
        current = next;
    }
}

// Count the number of words in a string
int count_words(char *str) {
    int count = 0;
    char *token = strtok(str, " ");
    while (token != NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

// Count the number of occurrences of each word in a string
void count_occurrences(char *str) {
    node_t *head = NULL;

    char *token = strtok(str, " ");
    while (token != NULL) {
        node_t *node = search_node(head, token);
        if (node == NULL) {
            node = create_node(token);
            insert_node(&head, node);
        } else {
            node->count++;
        }
        token = strtok(NULL, " ");
    }

    // Print the word counts
    node_t *current = head;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }

    // Free the linked list
    free_list(head);
}

int main() {
    char str[] = "This is a sample string with multiple words and some repeated words.";

    // Count the number of words in the string
    int word_count = count_words(str);
    printf("The string contains %d words.\n", word_count);

    // Count the number of occurrences of each word in the string
    count_occurrences(str);

    return 0;
}