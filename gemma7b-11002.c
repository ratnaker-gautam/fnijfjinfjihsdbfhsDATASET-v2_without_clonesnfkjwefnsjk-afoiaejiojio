//Gemma-7B DATASET v1.0 Category: Building a XML Parser ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
  char *data;
  struct Node *next;
} Node;

void parse_xml(char *xml_data) {
  Node *head = NULL;
  char *buffer = malloc(MAX_BUFFER_SIZE);
  int i = 0;

  while (xml_data[i] != '\0') {
    switch (xml_data[i]) {
      case '<':
        buffer = realloc(buffer, MAX_BUFFER_SIZE * 2);
        head = insert_node(buffer, head);
        i++;
        break;
      case '>':
        head = traverse_nodes(head);
        i++;
        break;
      default:
        buffer[i - 1] = xml_data[i];
        i++;
    }
  }

  free(buffer);
}

void insert_node(char *data, Node *head) {
  Node *new_node = malloc(sizeof(Node));
  new_node->data = strdup(data);
  new_node->next = head;
  head = new_node;
  return head;
}

void traverse_nodes(Node *head) {
  Node *current_node = head;

  while (current_node) {
    printf("%s\n", current_node->data);
    current_node = current_node->next;
  }

  return;
}

int main() {
  char *xml_data = "<foo><b>Hello, world!</b></foo>";
  parse_xml(xml_data);

  return 0;
}