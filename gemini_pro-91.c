//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node structure for a linked list
typedef struct node {
  int data;
  struct node *next;
} node_t;

// Queue structure
typedef struct queue {
  node_t *front, *rear;
  int size;
} queue_t;

// Create a new queue
queue_t *create_queue() {
  queue_t *q = malloc(sizeof(queue_t));
  q->front = q->rear = NULL;
  q->size = 0;
  return q;
}

// Enqueue an element into the queue
void enqueue(queue_t *q, int data) {
  node_t *new_node = malloc(sizeof(node_t));
  new_node->data = data;
  new_node->next = NULL;

  if (q->rear == NULL) {
    q->front = q->rear = new_node;
  } else {
    q->rear->next = new_node;
    q->rear = new_node;
  }

  q->size++;
}

// Dequeue an element from the queue
int dequeue(queue_t *q) {
  if (q->front == NULL) {
    return -1;
  }

  node_t *temp = q->front;
  int data = temp->data;

  q->front = q->front->next;
  if (q->front == NULL) {
    q->rear = NULL;
  }

  free(temp);
  q->size--;

  return data;
}

// Print the queue
void print_queue(queue_t *q) {
  node_t *temp = q->front;
  while (temp != NULL) {
    printf("%d ", temp->data);
    temp = temp->next;
  }
  printf("\n");
}

// Free the queue
void free_queue(queue_t *q) {
  node_t *temp;
  while (q->front != NULL) {
    temp = q->front;
    q->front = q->front->next;
    free(temp);
  }
  free(q);
}

// Main function
int main() {
  queue_t *q = create_queue();

  enqueue(q, 1);
  enqueue(q, 2);
  enqueue(q, 3);
  enqueue(q, 4);
  enqueue(q, 5);

  print_queue(q);

  printf("Dequeued: %d\n", dequeue(q));
  printf("Dequeued: %d\n", dequeue(q));
  printf("Dequeued: %d\n", dequeue(q));

  print_queue(q);

  free_queue(q);

  return 0;
}