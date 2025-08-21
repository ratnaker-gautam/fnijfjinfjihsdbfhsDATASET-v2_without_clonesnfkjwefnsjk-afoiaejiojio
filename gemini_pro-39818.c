//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A node in a linked list
struct node {
  int data;
  struct node *next;
};

// A queue is a FIFO (First-In-First-Out) data structure
struct queue {
  struct node *head;
  struct node *tail;
};

// Create a new queue
struct queue *create_queue() {
  struct queue *q = malloc(sizeof(struct queue));
  q->head = NULL;
  q->tail = NULL;
  return q;
}

// Enqueue an item into the queue
void enqueue(struct queue *q, int data) {
  struct node *new_node = malloc(sizeof(struct node));
  new_node->data = data;
  new_node->next = NULL;

  if (q->head == NULL) {
    q->head = new_node;
    q->tail = new_node;
  } else {
    q->tail->next = new_node;
    q->tail = new_node;
  }
}

// Dequeue an item from the queue
int dequeue(struct queue *q) {
  if (q->head == NULL) {
    return -1;  // Queue is empty
  }

  int data = q->head->data;
  struct node *old_head = q->head;
  q->head = q->head->next;

  free(old_head);

  if (q->head == NULL) {
    q->tail = NULL;
  }

  return data;
}

// Print the queue
void print_queue(struct queue *q) {
  struct node *current = q->head;
  while (current != NULL) {
    printf("%d ", current->data);
    current = current->next;
  }
  printf("\n");
}

// Main function
int main() {
  struct queue *q = create_queue();

  enqueue(q, 1);
  enqueue(q, 2);
  enqueue(q, 3);
  enqueue(q, 4);
  enqueue(q, 5);

  print_queue(q);  // Output: 1 2 3 4 5

  dequeue(q);
  dequeue(q);

  print_queue(q);  // Output: 3 4 5

  enqueue(q, 6);
  enqueue(q, 7);

  print_queue(q);  // Output: 3 4 5 6 7

  return 0;
}