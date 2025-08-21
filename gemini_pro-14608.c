//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A simple node in a linked list
typedef struct node {
  int data;
  struct node *next;
  struct node *prev;
} node;

// A linked list
typedef struct list {
  node *head;
  node *tail;
  int size;
} list;

// Create a new linked list
list *create_list() {
  list *l = malloc(sizeof(list));
  l->head = NULL;
  l->tail = NULL;
  l->size = 0;
  return l;
}

// Insert a new node at the head of the list
void insert_head(list *l, int data) {
  node *n = malloc(sizeof(node));
  n->data = data;
  n->next = l->head;
  n->prev = NULL;
  if (l->head != NULL) {
    l->head->prev = n;
  }
  l->head = n;
  if (l->tail == NULL) {
    l->tail = n;
  }
  l->size++;
}

// Insert a new node at the tail of the list
void insert_tail(list *l, int data) {
  node *n = malloc(sizeof(node));
  n->data = data;
  n->next = NULL;
  n->prev = l->tail;
  if (l->tail != NULL) {
    l->tail->next = n;
  }
  l->tail = n;
  if (l->head == NULL) {
    l->head = n;
  }
  l->size++;
}

// Remove the head of the list
int remove_head(list *l) {
  if (l->head == NULL) {
    return -1;
  }
  int data = l->head->data;
  node *n = l->head;
  l->head = l->head->next;
  if (l->head != NULL) {
    l->head->prev = NULL;
  }
  free(n);
  l->size--;
  return data;
}

// Remove the tail of the list
int remove_tail(list *l) {
  if (l->tail == NULL) {
    return -1;
  }
  int data = l->tail->data;
  node *n = l->tail;
  l->tail = l->tail->prev;
  if (l->tail != NULL) {
    l->tail->next = NULL;
  }
  free(n);
  l->size--;
  return data;
}

// Print the list
void print_list(list *l) {
  node *n = l->head;
  while (n != NULL) {
    printf("%d ", n->data);
    n = n->next;
  }
  printf("\n");
}

// Free the list
void free_list(list *l) {
  node *n = l->head;
  while (n != NULL) {
    node *next = n->next;
    free(n);
    n = next;
  }
  free(l);
}

// Example usage
int main() {
  list *l = create_list();
  insert_head(l, 10);
  insert_head(l, 20);
  insert_head(l, 30);
  insert_tail(l, 40);
  insert_tail(l, 50);
  insert_tail(l, 60);
  print_list(l);  // Output: 30 20 10 40 50 60
  remove_head(l);
  remove_tail(l);
  print_list(l);  // Output: 20 10 40 50
  free_list(l);
  return 0;
}