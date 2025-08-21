//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node structure
typedef struct node {
  char *data;
  struct node *next;
} node;

// Function to create a new node
node *create_node(char *data) {
  node *new_node = malloc(sizeof(node));
  new_node->data = malloc(strlen(data) + 1);
  strcpy(new_node->data, data);
  new_node->next = NULL;
  return new_node;
}

// Function to parse a string into a linked list of nodes
node *parse_string(char *string) {
  node *head = NULL;
  node *current = NULL;

  char *token = strtok(string, " ");
  while (token != NULL) {
    if (head == NULL) {
      head = create_node(token);
      current = head;
    } else {
      current->next = create_node(token);
      current = current->next;
    }

    token = strtok(NULL, " ");
  }

  return head;
}

// Function to print a linked list of nodes
void print_list(node *head) {
  node *current = head;

  while (current != NULL) {
    printf("%s ", current->data);
    current = current->next;
  }

  printf("\n");
}

// Function to free a linked list of nodes
void free_list(node *head) {
  node *current = head;

  while (current != NULL) {
    node *next = current->next;
    free(current->data);
    free(current);
    current = next;
  }
}

// Main function
int main() {
  char *string = "Hello, world! This is a test.";

  node *head = parse_string(string);
  print_list(head);

  free_list(head);

  return 0;
}