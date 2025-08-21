//GEMINI-pro DATASET v1.0 Category: Queue Implementation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>

#define QUEUE_SIZE 100

typedef struct {
    void *data;
    size_t size;
} queue_element_t;

typedef struct {
    queue_element_t *elements[QUEUE_SIZE];
    size_t head;
    size_t tail;
    pthread_mutex_t mutex;
} queue_t;

queue_t *queue_create() {
    queue_t *queue = malloc(sizeof(queue_t));
    if (!queue) {
        return NULL;
    }
    queue->head = 0;
    queue->tail = 0;
    for (int i = 0; i < QUEUE_SIZE; i++) {
        queue->elements[i] = NULL;
    }
    pthread_mutex_init(&queue->mutex, NULL);
    return queue;
}

void queue_destroy(queue_t *queue) {
    for (int i = 0; i < QUEUE_SIZE; i++) {
        free(queue->elements[i]);
    }
    free(queue);
}

bool queue_is_empty(queue_t *queue) {
    return queue->head == queue->tail;
}

bool queue_is_full(queue_t *queue) {
    return (queue->tail + 1) % QUEUE_SIZE == queue->head;
}

bool queue_enqueue(queue_t *queue, void *data, size_t size) {
    pthread_mutex_lock(&queue->mutex);
    if (queue_is_full(queue)) {
        pthread_mutex_unlock(&queue->mutex);
        return false;
    }
    queue->elements[queue->tail] = malloc(size);
    if (!queue->elements[queue->tail]) {
        pthread_mutex_unlock(&queue->mutex);
        return false;
    }
    memcpy(queue->elements[queue->tail], data, size);
    queue->tail = (queue->tail + 1) % QUEUE_SIZE;
    pthread_mutex_unlock(&queue->mutex);
    return true;
}

bool queue_dequeue(queue_t *queue, void *data, size_t size) {
    pthread_mutex_lock(&queue->mutex);
    if (queue_is_empty(queue)) {
        pthread_mutex_unlock(&queue->mutex);
        return false;
    }
    memcpy(data, queue->elements[queue->head], queue->elements[queue->head]->size);
    free(queue->elements[queue->head]);
    queue->head = (queue->head + 1) % QUEUE_SIZE;
    pthread_mutex_unlock(&queue->mutex);
    return true;
}

int main() {
    queue_t *queue = queue_create();
    if (!queue) {
        return EXIT_FAILURE;
    }

    // Enqueue some data
    for (int i = 0; i < QUEUE_SIZE; i++) {
        int data = i;
        if (!queue_enqueue(queue, &data, sizeof(int))) {
            queue_destroy(queue);
            return EXIT_FAILURE;
        }
    }

    // Dequeue all the data
    for (int i = 0; i < QUEUE_SIZE; i++) {
        int data;
        if (!queue_dequeue(queue, &data, sizeof(int))) {
            queue_destroy(queue);
            return EXIT_FAILURE;
        }
        printf("%d\n", data);
    }

    queue_destroy(queue);
    return EXIT_SUCCESS;
}