//Code Llama-13B DATASET v1.0 Category: Data structures visualization ; Style: Cyberpunk
// Cyberpunk-style Data structures visualization example program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Structures

// Node structure
typedef struct Node {
  int value;
  struct Node* next;
  struct Node* prev;
} Node;

// List structure
typedef struct List {
  Node* head;
  Node* tail;
  int size;
} List;

// Functions

// Create a new node
Node* new_node(int value) {
  Node* node = malloc(sizeof(Node));
  node->value = value;
  node->next = NULL;
  node->prev = NULL;
  return node;
}

// Create a new list
List* new_list() {
  List* list = malloc(sizeof(List));
  list->head = NULL;
  list->tail = NULL;
  list->size = 0;
  return list;
}

// Add a node to the list
void add_node(List* list, int value) {
  Node* node = new_node(value);
  if (list->size == 0) {
    list->head = node;
    list->tail = node;
  } else {
    list->tail->next = node;
    node->prev = list->tail;
    list->tail = node;
  }
  list->size++;
}

// Remove a node from the list
void remove_node(List* list, Node* node) {
  if (list->size == 1) {
    list->head = NULL;
    list->tail = NULL;
  } else if (node == list->head) {
    list->head = node->next;
    node->next->prev = NULL;
  } else if (node == list->tail) {
    list->tail = node->prev;
    node->prev->next = NULL;
  } else {
    node->prev->next = node->next;
    node->next->prev = node->prev;
  }
  free(node);
  list->size--;
}

// Print the list
void print_list(List* list) {
  Node* node = list->head;
  while (node != NULL) {
    printf("%d ", node->value);
    node = node->next;
  }
  printf("\n");
}

// Main function
int main() {
  List* list = new_list();
  add_node(list, 1);
  add_node(list, 2);
  add_node(list, 3);
  add_node(list, 4);
  add_node(list, 5);
  print_list(list);
  remove_node(list, list->head);
  print_list(list);
  remove_node(list, list->tail);
  print_list(list);
  remove_node(list, list->head);
  print_list(list);
  return 0;
}