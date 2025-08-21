//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JSON_Node {
  char type;
  union {
    int integer_value;
    double double_value;
    char *string_value;
  } data;
  struct JSON_Node *next;
} JSON_Node;

JSON_Node *parse_json(char *json_string) {
  JSON_Node *head = NULL;
  JSON_Node *tail = NULL;

  // Allocate memory for the first node
  head = malloc(sizeof(JSON_Node));
  tail = head;
  tail->type = 'o';
  tail->data.string_value = strdup(json_string);

  // Parse the remaining JSON string
  parse_json_recursively(head, json_string, tail);

  return head;
}

void parse_json_recursively(JSON_Node *node, char *json_string, JSON_Node *tail) {
  char *key, *value;
  int i = 0;

  // Check if the JSON string has reached the end
  if (json_string[i] == '\0') {
    return;
  }

  // Extract the key-value pair
  key = strchr(json_string, ':') + 1;
  value = strchr(key, ',') ? strchr(key, ',') : NULL;

  // Allocate memory for a new node
  tail->next = malloc(sizeof(JSON_Node));
  tail = tail->next;

  // Set the node's type and data
  tail->type = 'o';
  tail->data.string_value = strdup(key);

  // Parse the value recursively
  parse_json_recursively(node, value, tail);

  // Increment the index
  i++;
}

int main() {
  char json_string[] = "{ 'name': 'John Doe', 'age': 30, 'interests': ['music', 'reading', 'coding'] }";
  JSON_Node *node = parse_json(json_string);

  // Print the JSON data
  printf("Name: %s\n", node->data.string_value);
  printf("Age: %d\n", node->next->data.integer_value);
  printf("Interests: ");
  for (node = node->next->next; node; node = node->next) {
    printf("%s, ", node->data.string_value);
  }

  return 0;
}