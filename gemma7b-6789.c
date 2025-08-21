//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
  char *data;
  struct Node *next;
} Node;

Node *insert_node(Node *head, char *data) {
  Node *new_node = malloc(sizeof(Node));
  new_node->data = strdup(data);
  new_node->next = NULL;

  if (head == NULL) {
    head = new_node;
  } else {
    head->next = new_node;
  }

  return head;
}

int main() {
  char *json_string = "{ 'name': 'Ada Lovelace', 'age': 19, 'interests': ['coding', 'mathematics', 'science'] }";

  Node *head = NULL;

  // Parse JSON string
  for (char *ptr = json_string; *ptr != '\0'; ptr++) {
    char key[20] = "";
    char value[20] = "";

    // Key-value pair
    if (*ptr == '"') {
      int i = 0;
      for (ptr++; *ptr != '"' && i < 20; ptr++, i++) {
        key[i] = *ptr;
      }
      key[i] = '\0';

      // Value
      ptr++;
      i = 0;
      for (ptr++; *ptr != '}' && i < 20; ptr++, i++) {
        value[i] = *ptr;
      }
      value[i] = '\0';

      insert_node(head, key);
      insert_node(head, value);
    }
  }

  // Print JSON data
  for (Node *node = head; node; node = node->next) {
    printf("%s: %s\n", node->data, node->next->data);
  }

  return 0;
}