//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JSON_Node {
  char type;
  union {
    int number;
    double decimal;
    char *string;
    struct JSON_Node *object;
    struct JSON_Node **array;
  } data;
  struct JSON_Node *next;
} JSON_Node;

JSON_Node *parse_json(char *json_string) {
  JSON_Node *head = NULL;
  JSON_Node *current = NULL;
  char *buffer = malloc(MAX_BUFFER_SIZE);
  char *json_buffer = strdup(json_string);

  // Eat the opening brace
  json_buffer++;

  // Iterate over the JSON string
  while (*json_buffer) {
    switch (*json_buffer) {
      case ' ':
      case ',':
      case ']':
      case '}':
        break;
      case '"':
        current = malloc(sizeof(JSON_Node));
        current->type = 's';
        current->data.string = malloc(MAX_BUFFER_SIZE);
        current->next = NULL;
        if (head == NULL) {
          head = current;
        } else {
          current->next = head;
          head = current;
        }
        head = parse_json(json_buffer + 1);
        break;
      default:
        current = malloc(sizeof(JSON_Node));
        current->type = 'n';
        current->data.number = atoi(json_buffer);
        current->next = NULL;
        if (head == NULL) {
          head = current;
        } else {
          current->next = head;
          head = current;
        }
        head = parse_json(json_buffer + 1);
    }
    json_buffer++;
  }

  free(buffer);
  free(json_buffer);

  return head;
}

int main() {
  char *json_string = "{ 'name': 'John Doe', 'age': 30, 'interests': ['music', 'reading', 'coding'] }";
  JSON_Node *json_tree = parse_json(json_string);

  // Print the JSON tree
  JSON_Node *current = json_tree;
  while (current) {
    switch (current->type) {
      case 's':
        printf("String: %s\n", current->data.string);
        break;
      case 'n':
        printf("Number: %d\n", current->data.number);
        break;
    }
    current = current->next;
  }

  return 0;
}