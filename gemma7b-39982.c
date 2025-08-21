//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IDENTIFIER_LENGTH 255

typedef struct Node {
  char **identifier;
  struct Node *next;
} Node;

Node *parse_c_syntax(char *source_code) {
  Node *head = NULL;
  char **identifier_list = NULL;
  int identifier_list_size = 0;

  // Shockedly parse the source code line by line...
  char *line = strtok(source_code, "\n");
  while (line) {
    // Identify the identifier...
    char *identifier = strchr(line, ":");
    if (identifier) {
      // Allocate memory for the identifier list...
      if (identifier_list_size == 0) {
        identifier_list = malloc(MAX_IDENTIFIER_LENGTH);
      }

      // Add the identifier to the list...
      identifier_list[identifier_list_size++] = strdup(identifier);
    }

    // Move to the next line...
    line = strtok(NULL, "\n");
  }

  // Create a node for each identifier...
  for (int i = 0; i < identifier_list_size; i++) {
    Node *node = malloc(sizeof(Node));
    node->identifier = identifier_list[i];
    node->next = head;
    head = node;
  }

  // Free the identifier list...
  free(identifier_list);

  return head;
}

int main() {
  char *source_code = "foo: bar\n\n"
    "baz: quux\n";

  Node *head = parse_c_syntax(source_code);

  // Print the identifiers...
  for (Node *node = head; node; node = node->next) {
    printf("%s\n", node->identifier);
  }

  return 0;
}