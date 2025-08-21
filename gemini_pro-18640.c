//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node for a word and its frequency
typedef struct node {
    char *word;
    int frequency;
    struct node *next;
} node_t;

// Function to create a new node
node_t *create_node(char *word) {
    node_t *new_node = malloc(sizeof(node_t));
    new_node->word = strdup(word);
    new_node->frequency = 1;
    new_node->next = NULL;
    return new_node;
}

// Function to insert a node into a linked list
void insert_node(node_t **head, node_t *new_node) {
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

// Function to count the frequency of words in a text file
void count_words(char *filename) {
    // Open the text file
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return;
    }

    // Create a linked list to store the words and their frequencies
    node_t *head = NULL;

    // Read the text file line by line
    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Tokenize the line into words
        char *token = strtok(line, " ");
        while (token != NULL) {
            // Convert the token to lowercase
            for (int i = 0; token[i] != '\0'; i++) {
                token[i] = tolower(token[i]);
            }

            // Check if the word is already in the linked list
            node_t *current = head;
            int found = 0;
            while (current != NULL) {
                if (strcmp(current->word, token) == 0) {
                    current->frequency++;
                    found = 1;
                    break;
                }
                current = current->next;
            }

            // If the word is not in the linked list, add it
            if (!found) {
                node_t *new_node = create_node(token);
                insert_node(&head, new_node);
            }

            // Get the next token
            token = strtok(NULL, " ");
        }
    }

    // Close the text file
    fclose(fp);

    // Print the words and their frequencies
    node_t *current = head;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->frequency);
        current = current->next;
    }

    // Free the linked list
    current = head;
    while (current != NULL) {
        node_t *next = current->next;
        free(current->word);
        free(current);
        current = next;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    count_words(argv[1]);

    return 0;
}