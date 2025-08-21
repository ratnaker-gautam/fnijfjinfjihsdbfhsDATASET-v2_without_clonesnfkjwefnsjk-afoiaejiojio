//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define QUEUE_SIZE 10
#define TRUE 1
#define FALSE 0

typedef struct {
    int items[QUEUE_SIZE];
    int count;
    int head;
    int tail;
    pthread_mutex_t mutex;
} queue_t;

void queue_init(queue_t *queue) {
    queue->count = 0;
    queue->head = 0;
    queue->tail = 0;
    pthread_mutex_init(&queue->mutex, NULL);
}

int queue_is_full(queue_t *queue) {
    return ((queue->count + 1) % QUEUE_SIZE == queue->head);
}

int queue_is_empty(queue_t *queue) {
    return (queue->count == 0);
}

void queue_enqueue(queue_t *queue, int item) {
    if (queue_is_full(queue)) {
        fprintf(stderr, "Queue is full. Cannot enqueue %d.\n", item);
        return;
    }

    pthread_mutex_lock(&queue->mutex);

    queue->items[queue->tail] = item;
    queue->tail = (queue->tail + 1) % QUEUE_SIZE;
    queue->count++;

    pthread_mutex_unlock(&queue->mutex);
}

int queue_dequeue(queue_t *queue) {
    if (queue_is_empty(queue)) {
        fprintf(stderr, "Queue is empty. Cannot dequeue.\n");
        return -1;
    }

    int item;

    pthread_mutex_lock(&queue->mutex);

    item = queue->items[queue->head];
    queue->head = (queue->head + 1) % QUEUE_SIZE;
    queue->count--;

    pthread_mutex_unlock(&queue->mutex);

    return item;
}

int main() {
    queue_t queue;
    queue_init(&queue);

    for (int i = 0; i < 11; i++) {
        queue_enqueue(&queue, i);
        printf("Enqueued %d\n", i);
    }

    int dequeued;
    for (int i = 0; i < 10; i++) {
        dequeued = queue_dequeue(&queue);
        printf("Dequeued %d\n", dequeued);
    }

    dequeued = queue_dequeue(&queue);
    printf("Dequeued %d (should print -1)\n", dequeued);

    return 0;
}