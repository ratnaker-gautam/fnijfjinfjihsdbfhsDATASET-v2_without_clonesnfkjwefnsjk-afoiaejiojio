//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024

typedef struct node_t {
  char *data;
  struct node_t *next;
} node_t;

node_t *head = NULL;

void add_to_list(char *data) {
  node_t *new_node = malloc(sizeof(node_t));
  new_node->data = strdup(data);
  new_node->next = head;
  head = new_node;
}

void print_list() {
  node_t *current = head;
  while (current != NULL) {
    printf("%s\n", current->data);
    current = current->next;
  }
}

int main() {
  char input[MAX_INPUT_SIZE];

  printf("Hey there, let's parse some C syntax together!\n");

  while (1) {
    printf("Enter a line of C syntax (or \"quit\" to exit):\n");
    fgets(input, MAX_INPUT_SIZE, stdin);

    if (strcmp(input, "quit\n") == 0) {
      break;
    }

    // Tokenize the input string
    char *token = strtok(input, " ;\n");
    while (token != NULL) {
      add_to_list(token);
      token = strtok(NULL, " ;\n");
    }
  }

  printf("\nHere's the list of tokens we parsed:\n");
  print_list();

  return 0;
}