//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
  char data;
  struct Node *next;
} Node;

Node *create_node(char data) {
  Node *node = malloc(sizeof(Node));
  node->data = data;
  node->next = NULL;
  return node;
}

void insert_node(Node **head, char data) {
  Node *new_node = create_node(data);
  if (*head == NULL) {
    *head = new_node;
  } else {
    Node *current = *head;
    while (current->next != NULL) {
      current = current->next;
    }
    current->next = new_node;
  }
}

void print_list(Node *head) {
  if (head == NULL) {
    printf("The list is empty.\n");
  } else {
    Node *current = head;
    while (current != NULL) {
      printf("%c ", current->data);
      current = current->next;
    }
    printf("\n");
  }
}

void free_list(Node *head) {
  if (head == NULL) {
    return;
  } else {
    Node *current = head;
    while (current != NULL) {
      Node *next = current->next;
      free(current);
      current = next;
    }
  }
}

int main() {
  Node *head = NULL;
  char *str = "Hello, world!";
  int len = strlen(str);
  for (int i = 0; i < len; i++) {
    insert_node(&head, str[i]);
  }
  print_list(head);
  free_list(head);
  return 0;
}