//GEMINI-pro DATASET v1.0 Category: Queue Implementation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct queue {
    int *items;
    int head;
    int tail;
    int size;
} queue_t;

queue_t *queue_create(int size) {
    queue_t *queue = malloc(sizeof(queue_t));
    if (queue == NULL) {
        return NULL;
    }
    queue->size = size;
    queue->items = malloc(sizeof(int) * size);
    if (queue->items == NULL) {
        free(queue);
        return NULL;
    }
    queue->head = 0;
    queue->tail = 0;
    return queue;
}

void queue_destroy(queue_t *queue) {
    if (queue == NULL) {
        return;
    }
    free(queue->items);
    free(queue);
}

int queue_enqueue(queue_t *queue, int item) {
    if (queue == NULL) {
        return -1;
    }
    if ((queue->tail + 1) % queue->size == queue->head) {
        return -1;
    }
    queue->items[queue->tail] = item;
    queue->tail = (queue->tail + 1) % queue->size;
    return 0;
}

int queue_dequeue(queue_t *queue, int *item) {
    if (queue == NULL) {
        return -1;
    }
    if (queue->head == queue->tail) {
        return -1;
    }
    *item = queue->items[queue->head];
    queue->head = (queue->head + 1) % queue->size;
    return 0;
}

int main() {
    queue_t *queue = queue_create(10);
    if (queue == NULL) {
        return -1;
    }
    for (int i = 0; i < 10; i++) {
        queue_enqueue(queue, i);
    }
    int item;
    while (queue_dequeue(queue, &item) == 0) {
        printf("%d ", item);
    }
    printf("\n");
    queue_destroy(queue);
    return 0;
}