//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

typedef struct Node {
  char data[MAX_BUFFER_SIZE];
  struct Node* next;
} Node;

void parse_c_syntax(char* source) {
  Node* head = NULL;
  Node* tail = NULL;

  // Lexical analysis
  char* token = strtok(source, "()[],{}");

  // Syntax tree construction
  while (token) {
    Node* new_node = malloc(sizeof(Node));
    strcpy(new_node->data, token);
    new_node->next = NULL;

    if (head == NULL) {
      head = new_node;
      tail = new_node;
    } else {
      tail->next = new_node;
      tail = new_node;
    }

    token = strtok(NULL, "()[],{}");
  }

  // Print the syntax tree
  tail = head;
  while (tail) {
    printf("%s ", tail->data);
    tail = tail->next;
  }

  printf("\n");

  // Free the memory
  tail = head;
  while (tail) {
    free(tail);
    tail = tail->next;
  }
}

int main() {
  char source[] = "int main() { printf(\"Hello, world!\"); }";
  parse_c_syntax(source);

  return 0;
}