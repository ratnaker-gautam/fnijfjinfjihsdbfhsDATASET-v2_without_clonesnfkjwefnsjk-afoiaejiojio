//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
  char data[MAX_BUFFER_SIZE];
  struct Node* next;
} Node;

Node* parse_c_syntax(char* source) {
  Node* head = NULL;
  Node* tail = NULL;

  // Tokenization
  char* token = strtok(source, "()[],{}");

  // Parsing
  while (token) {
    Node* node = malloc(sizeof(Node));

    strcpy(node->data, token);

    if (head == NULL) {
      head = tail = node;
    } else {
      tail->next = node;
      tail = node;
    }

    token = strtok(NULL, "()[],{}");
  }

  return head;
}

int main() {
  char source[] = "int main() { return 0; }";

  Node* head = parse_c_syntax(source);

  // Traversal
  for (Node* node = head; node; node = node->next) {
    printf("%s ", node->data);
  }

  printf("\n");

  return 0;
}