//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a node in the word frequency linked list
typedef struct node {
  char *word;
  int count;
  struct node *next;
} node_t;

// Create a new node with the given word and count
node_t *create_node(char *word, int count) {
  node_t *new_node = malloc(sizeof(node_t));
  new_node->word = strdup(word);
  new_node->count = count;
  new_node->next = NULL;
  return new_node;
}

// Insert a new node into the linked list in sorted order
void insert_node(node_t **head, node_t *new_node) {
  node_t *current = *head;
  node_t *previous = NULL;

  while (current != NULL && strcmp(current->word, new_node->word) < 0) {
    previous = current;
    current = current->next;
  }

  if (previous == NULL) {
    *head = new_node;
  } else {
    previous->next = new_node;
  }
  new_node->next = current;
}

// Free the memory allocated for the linked list
void free_list(node_t *head) {
  node_t *current = head;

  while (current != NULL) {
    node_t *next = current->next;
    free(current->word);
    free(current);
    current = next;
  }
}

// Read the input text from standard input and count the frequency of each word
int main() {
  char *line = NULL;
  size_t len = 0;
  ssize_t read;

  // Create a hash table to store the word frequencies
  node_t *head = NULL;

  // Read each line of input text
  while ((read = getline(&line, &len, stdin)) != -1) {
    // Tokenize the line into words
    char *token = strtok(line, " ");

    // Count the frequency of each word
    while (token != NULL) {
      // Create a new node for the word
      node_t *new_node = create_node(token, 1);

      // Insert the new node into the linked list
      insert_node(&head, new_node);

      // Get the next token
      token = strtok(NULL, " ");
    }
  }

  // Print the word frequencies
  node_t *current = head;

  while (current != NULL) {
    printf("%s: %d\n", current->word, current->count);
    current = current->next;
  }

  // Free the memory allocated for the input text
  free(line);

  // Free the memory allocated for the linked list
  free_list(head);

  return 0;
}