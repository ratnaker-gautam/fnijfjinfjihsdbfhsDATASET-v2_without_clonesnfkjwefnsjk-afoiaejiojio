//GEMINI-pro DATASET v1.0 Category: Queue Implementation ; Style: paranoid
#include <stdlib.h>

typedef struct node_s {
  int data;
  struct node_s *next;
} node_t;

typedef struct queue_s {
  node_t *head;
  node_t *tail;
} queue_t;

queue_t *queue_create(void) {
  queue_t *queue = malloc(sizeof(*queue));
  if (queue == NULL) {
    return NULL;
  }
  queue->head = queue->tail = NULL;
  return queue;
}

void queue_destroy(queue_t *queue) {
  if (queue == NULL) {
    return;
  }
  while (queue->head != NULL) {
    node_t *node = queue->head;
    queue->head = queue->head->next;
    free(node);
  }
  free(queue);
}

int queue_is_empty(const queue_t *queue) {
  if (queue == NULL) {
    return 1;
  }
  return queue->head == NULL;
}

int queue_enqueue(queue_t *queue, int data) {
  if (queue == NULL) {
    return -1;
  }
  node_t *node = malloc(sizeof(*node));
  if (node == NULL) {
    return -1;
  }
  node->data = data;
  node->next = NULL;
  if (queue->head == NULL) {
    queue->head = node;
  } else {
    queue->tail->next = node;
  }
  queue->tail = node;
  return 0;
}

int queue_dequeue(queue_t *queue) {
  if (queue == NULL || queue->head == NULL) {
    return -1;
  }
  node_t *node = queue->head;
  int data = node->data;
  queue->head = queue->head->next;
  if (queue->head == NULL) {
    queue->tail = NULL;
  }
  free(node);
  return data;
}

int queue_peek(const queue_t *queue) {
  if (queue == NULL || queue->head == NULL) {
    return -1;
  }
  return queue->head->data;
}

int queue_size(const queue_t *queue) {
  if (queue == NULL) {
    return -1;
  }
  int size = 0;
  node_t *node = queue->head;
  while (node != NULL) {
    size++;
    node = node->next;
  }
  return size;
}

int main(void) {
  queue_t *queue = queue_create();
  if (queue == NULL) {
    return EXIT_FAILURE;
  }

  queue_enqueue(queue, 1);
  queue_enqueue(queue, 2);
  queue_enqueue(queue, 3);

  while (!queue_is_empty(queue)) {
    printf("%d\n", queue_dequeue(queue));
  }

  queue_destroy(queue);

  return EXIT_SUCCESS;
}