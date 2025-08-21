//GEMINI-pro DATASET v1.0 Category: Linked list operations ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

// Define the node structure
typedef struct node {
  int data;
  struct node *next;
  pthread_mutex_t mutex;
} node;

// Define the list structure
typedef struct list {
  struct node *head;
  pthread_mutex_t mutex;
} list;

// Create a new node
node* create_node(int data) {
  node *new_node = (node*)malloc(sizeof(node));
  new_node->data = data;
  new_node->next = NULL;
  pthread_mutex_init(&(new_node->mutex), NULL);
  return new_node;
}

// Create a new list
list* create_list() {
  list *new_list = (list*)malloc(sizeof(list));
  new_list->head = NULL;
  pthread_mutex_init(&(new_list->mutex), NULL);
  return new_list;
}

// Insert a node at the beginning of the list
void insert_at_beginning(list *l, int data) {
  pthread_mutex_lock(&(l->mutex));
  node *new_node = create_node(data);
  new_node->next = l->head;
  l->head = new_node;
  pthread_mutex_unlock(&(l->mutex));
}

// Insert a node at the end of the list
void insert_at_end(list *l, int data) {
  pthread_mutex_lock(&(l->mutex));
  node *new_node = create_node(data);
  if (l->head == NULL) {
    l->head = new_node;
  } else {
    node *current = l->head;
    while (current->next != NULL) {
      current = current->next;
    }
    current->next = new_node;
  }
  pthread_mutex_unlock(&(l->mutex));
}

// Delete a node from the list
void delete_node(list *l, int data) {
  pthread_mutex_lock(&(l->mutex));
  if (l->head == NULL) {
    return;
  }
  if (l->head->data == data) {
    l->head = l->head->next;
    pthread_mutex_unlock(&(l->mutex));
    return;
  }
  node *current = l->head;
  while (current->next != NULL) {
    if (current->next->data == data) {
      current->next = current->next->next;
      pthread_mutex_unlock(&(l->mutex));
      return;
    }
    current = current->next;
  }
  pthread_mutex_unlock(&(l->mutex));
}

// Print the list
void print_list(list *l) {
  pthread_mutex_lock(&(l->mutex));
  node *current = l->head;
  while (current != NULL) {
    printf("%d ", current->data);
    current = current->next;
  }
  printf("\n");
  pthread_mutex_unlock(&(l->mutex));
}

// Main function
int main() {
  // Create a new list
  list *l = create_list();

  // Insert some nodes into the list
  insert_at_beginning(l, 1);
  insert_at_end(l, 2);
  insert_at_end(l, 3);
  insert_at_end(l, 4);
  insert_at_end(l, 5);

  // Print the list
  printf("Initial list: ");
  print_list(l);

  // Delete a node from the list
  delete_node(l, 3);

  // Print the list
  printf("List after deleting node 3: ");
  print_list(l);

  // Free the list
  node *current = l->head;
  while (current != NULL) {
    node *next = current->next;
    free(current);
    current = next;
  }
  free(l);

  return 0;
}