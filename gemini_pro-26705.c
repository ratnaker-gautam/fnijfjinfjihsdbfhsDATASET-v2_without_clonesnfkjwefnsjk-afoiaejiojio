//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char *word;
    int count;
    struct node *next;
} node_t;

int main() {
    // Initialize the linked list
    node_t *head = NULL;
    
    // Read the input file
    FILE *fp = fopen("input.txt", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }
    
    // Read each line of the file
    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Tokenize the line
        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            // Create a new node for the word
            node_t *new_node = malloc(sizeof(node_t));
            new_node->word = strdup(token);
            new_node->count = 1;
            new_node->next = NULL;
            
            // Insert the new node into the linked list
            node_t *current_node = head;
            while (current_node != NULL) {
                // If the word already exists in the linked list, increment its count
                if (strcmp(current_node->word, new_node->word) == 0) {
                    current_node->count++;
                    free(new_node->word);
                    free(new_node);
                    break;
                }
                
                // Otherwise, move to the next node
                current_node = current_node->next;
            }
            
            // If the word does not already exist in the linked list, add it to the head
            if (current_node == NULL) {
                new_node->next = head;
                head = new_node;
            }
            
            // Get the next token
            token = strtok(NULL, " \t\n");
        }
    }
    
    // Close the input file
    fclose(fp);
    
    // Print the word frequencies
    node_t *current_node = head;
    while (current_node != NULL) {
        printf("%s: %d\n", current_node->word, current_node->count);
        current_node = current_node->next;
    }
    
    // Free the linked list
    current_node = head;
    while (current_node != NULL) {
        node_t *next_node = current_node->next;
        free(current_node->word);
        free(current_node);
        current_node = next_node;
    }
    
    return EXIT_SUCCESS;
}