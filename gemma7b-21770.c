//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JSON_Node {
  char *key;
  struct JSON_Node *next;
  union {
    int number;
    double decimal;
    char *string;
  } value;
} JSON_Node;

JSON_Node *JSON_Parse(char *json_string) {
  JSON_Node *head = NULL;
  JSON_Node *current = NULL;
  char *buffer = NULL;
  int buffer_size = 0;
  int i = 0;

  // Allocate memory for the buffer
  if ((buffer = malloc(MAX_BUFFER_SIZE)) == NULL) {
    return NULL;
  }

  // Copy the JSON string into the buffer
  memcpy(buffer, json_string, strlen(json_string) + 1);

  // Iterate over the JSON string
  for (i = 0; buffer[i] != '\0'; i++) {
    // Check if the current character is a key
    if (buffer[i] == '"') {
      // Allocate memory for the key
      if ((current = malloc(sizeof(JSON_Node))) == NULL) {
        return NULL;
      }

      // Copy the key from the buffer
      current->key = strdup(buffer + i + 1);

      // Add the node to the linked list
      if (head == NULL) {
        head = current;
      } else {
        current->next = head;
        head = current;
      }
    }

    // Check if the current character is a value
    if (buffer[i] == ':', buffer[i - 1] == '"') {
      // Determine the data type of the value
      switch (buffer[i + 1]) {
        case 'n':
          current->value.number = atoi(buffer + i + 2);
          break;
        case 'f':
          current->value.decimal = atof(buffer + i + 2);
          break;
        case '"':
          current->value.string = strdup(buffer + i + 2);
          break;
      }
    }
  }

  // Free the memory allocated for the buffer
  free(buffer);

  // Return the head of the linked list
  return head;
}

int main() {
  char *json_string = "{ 'name': 'John Doe', 'age': 30, 'interests': ['music', 'reading', 'coding'] }";
  JSON_Node *head = JSON_Parse(json_string);

  // Print the JSON data
  for (JSON_Node *node = head; node; node = node->next) {
    printf("%s: %s\n", node->key, node->value.string);
  }

  return 0;
}