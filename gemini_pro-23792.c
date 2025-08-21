//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char *word;
    int count;
    struct node *next;
} node;

node *create_node(char *word) {
    node *new_node = malloc(sizeof(node));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = NULL;
    return new_node;
}

void insert_node(node **head, char *word) {
    node *new_node = create_node(word);
    if (*head == NULL) {
        *head = new_node;
    } else {
        node *current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

void print_list(node *head) {
    node *current = head;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }
}

int main() {
    FILE *fp;
    char *filename = "input.txt";
    char buffer[1024];

    // Open the file
    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Create a linked list to store the words and their counts
    node *head = NULL;

    // Read the file line by line
    while (fgets(buffer, sizeof(buffer), fp)) {
        // Tokenize the line into words
        char *token = strtok(buffer, " ,.-");
        while (token != NULL) {
            // Insert the word into the linked list
            insert_node(&head, token);
            // Get the next token
            token = strtok(NULL, " ,.-");
        }
    }

    // Close the file
    fclose(fp);

    // Print the linked list
    print_list(head);

    // Free the linked list
    node *current = head;
    while (current != NULL) {
        node *next = current->next;
        free(current->word);
        free(current);
        current = next;
    }

    return EXIT_SUCCESS;
}