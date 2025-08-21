//GEMINI-pro DATASET v1.0 Category: Queue Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NEON_SIGN_GREEN "\033[1;32m"
#define NEON_SIGN_RED "\033[1;31m"
#define NEON_SIGN_YELLOW "\033[1;33m"
#define NEON_SIGN_BLUE "\033[1;34m"
#define NEON_SIGN_MAGENTA "\033[1;35m"
#define NEON_SIGN_CYAN "\033[1;36m"
#define NEON_SIGN_RESET "\033[0m"

typedef struct neon_queue_node {
  char *data;
  struct neon_queue_node *next;
} neon_queue_node;

typedef struct neon_queue {
  neon_queue_node *head;
  neon_queue_node *tail;
  int size;
} neon_queue;

neon_queue *neon_queue_new() {
  neon_queue *queue = malloc(sizeof(neon_queue));
  queue->head = NULL;
  queue->tail = NULL;
  queue->size = 0;
  return queue;
}

void neon_queue_push(neon_queue *queue, char *data) {
  neon_queue_node *new_node = malloc(sizeof(neon_queue_node));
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
}

char *neon_queue_pop(neon_queue *queue) {
  if (queue->size == 0) {
    return NULL;
  }
  char *data = queue->head->data;
  neon_queue_node *old_head = queue->head;
  queue->head = queue->head->next;
  if (queue->head == NULL) {
    queue->tail = NULL;
  }
  queue->size--;
  free(old_head);
  return data;
}

char *neon_queue_peek(neon_queue *queue) {
  if (queue->size == 0) {
    return NULL;
  }
  return queue->head->data;
}

int neon_queue_size(neon_queue *queue) {
  return queue->size;
}

void neon_queue_print(neon_queue *queue) {
  neon_queue_node *current = queue->head;
  printf(NEON_SIGN_GREEN "Neon Queue:\n" NEON_SIGN_RESET);
  while (current != NULL) {
    printf(" - %s\n", current->data);
    current = current->next;
  }
}

int main() {
  neon_queue *queue = neon_queue_new();
  neon_queue_push(queue, "Data 1");
  neon_queue_push(queue, "Data 2");
  neon_queue_push(queue, "Data 3");
  neon_queue_print(queue);
  printf(NEON_SIGN_YELLOW "Popped: %s\n" NEON_SIGN_RESET, neon_queue_pop(queue));
  printf(NEON_SIGN_BLUE "Popped: %s\n" NEON_SIGN_RESET, neon_queue_pop(queue));
  neon_queue_push(queue, "Data 4");
  neon_queue_push(queue, "Data 5");
  neon_queue_print(queue);
  printf(NEON_SIGN_MAGENTA "Peeked: %s\n" NEON_SIGN_RESET, neon_queue_peek(queue));
  printf(NEON_SIGN_RED "Popped: %s\n" NEON_SIGN_RESET, neon_queue_pop(queue));
  printf(NEON_SIGN_CYAN "Size: %d\n" NEON_SIGN_RESET, neon_queue_size(queue));
  neon_queue_print(queue);
  while (neon_queue_size(queue) > 0) {
    neon_queue_pop(queue);
  }
  neon_queue_print(queue);
  return 0;
}