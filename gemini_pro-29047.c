//GEMINI-pro DATASET v1.0 Category: Queue Implementation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

typedef struct node {
  int data;
  struct node *next;
} node_t;

typedef struct queue {
  struct node *head;
  struct node *tail;
  int size;
} queue_t;

queue_t *queue_create(void) {
  queue_t *queue = malloc(sizeof(queue_t));
  if (queue == NULL) {
    return NULL;
  }

  queue->head = NULL;
  queue->tail = NULL;
  queue->size = 0;

  return queue;
}

void queue_destroy(queue_t *queue) {
  if (queue == NULL) {
    return;
  }

  node_t *current = queue->head;
  while (current != NULL) {
    node_t *next = current->next;
    free(current);
    current = next;
  }

  free(queue);
}

int queue_is_empty(queue_t *queue) {
  if (queue == NULL || queue->size == 0) {
    return 1;
  }

  return 0;
}

int queue_enqueue(queue_t *queue, int data) {
  if (queue == NULL) {
    return -1;
  }

  node_t *new_node = malloc(sizeof(node_t));
  if (new_node == NULL) {
    return -1;
  }

  new_node->data = data;
  new_node->next = NULL;

  if (queue->tail == NULL) {
    queue->head = new_node;
    queue->tail = new_node;
  } else {
    queue->tail->next = new_node;
    queue->tail = new_node;
  }

  queue->size++;

  return 0;
}

int queue_dequeue(queue_t *queue) {
  if (queue == NULL || queue->size == 0) {
    return -1;
  }

  int data = queue->head->data;

  node_t *next = queue->head->next;
  free(queue->head);
  queue->head = next;

  if (queue->head == NULL) {
    queue->tail = NULL;
  }

  queue->size--;

  return data;
}

int queue_peek(queue_t *queue) {
  if (queue == NULL || queue->size == 0) {
    return -1;
  }

  return queue->head->data;
}

int queue_size(queue_t *queue) {
  if (queue == NULL) {
    return -1;
  }

  return queue->size;
}

int main(void) {
  queue_t *queue = queue_create();

  queue_enqueue(queue, 1);
  queue_enqueue(queue, 2);
  queue_enqueue(queue, 3);

  printf("Queue size: %d\n", queue_size(queue));

  printf("Dequeue: %d\n", queue_dequeue(queue));
  printf("Dequeue: %d\n", queue_dequeue(queue));
  printf("Dequeue: %d\n", queue_dequeue(queue));

  printf("Queue size: %d\n", queue_size(queue));

  queue_destroy(queue);

  return 0;
}