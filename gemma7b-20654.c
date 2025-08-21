//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
  char data;
  struct Node* next;
} Node;

void parse_syntax(char* str) {
  Node* head = NULL;
  Node* tail = NULL;

  // Tokenize the string
  char* token = strtok(str, " ");

  // Iterate over the tokens
  while (token) {
    Node* new_node = malloc(sizeof(Node));
    new_node->data = token[0];
    new_node->next = NULL;

    if (head == NULL) {
      head = new_node;
      tail = new_node;
    } else {
      tail->next = new_node;
      tail = new_node;
    }
    token = strtok(NULL, " ");
  }

  // Print the nodes
  Node* current = head;
  while (current) {
    printf("%c ", current->data);
    current = current->next;
  }
  printf("\n");

  // Free the memory
  free(head);
}

int main() {
  parse_syntax("abc def ghk");
  parse_syntax("123 456");

  return 0;
}