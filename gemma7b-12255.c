//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
  char **data;
  struct Node *next;
} Node;

int main() {
  char json_data[] = "{ 'name': 'John Doe', 'age': 30 }";
  Node *head = NULL;

  // Parse JSON data recursively
  parse_json(json_data, head);

  // Print parsed data
  print_json(head);

  return 0;
}

void parse_json(char *data, Node *head) {
  // Allocate memory for a new node
  Node *new_node = malloc(sizeof(Node));

  // Copy data from the JSON string
  new_node->data = strdup(data);

  // If head is NULL, make it the first node
  if (head == NULL) {
    head = new_node;
  } else {
    new_node->next = head;
    head = new_node;
  }

  // Recursively parse nested JSON objects and arrays
  if (strchr(data, '{') || strchr(data, '[')) {
    parse_json(strchr(data, '{') ? strchr(data, '}') : strchr(data, ']'), head);
  }
}

void print_json(Node *head) {
  while (head) {
    printf("%s\n", head->data);
    head = head->next;
  }
}