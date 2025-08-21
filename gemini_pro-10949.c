//GEMINI-pro DATASET v1.0 Category: Queue Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>

#define QUEUE_SIZE 100

typedef struct _queue {
    int head;
    int tail;
    int size;
    int *array;
} queue_t;

queue_t *queue_create() {
    queue_t *queue = (queue_t *)malloc(sizeof(queue_t));
    if (queue == NULL) {
        return NULL;
    }

    queue->head = 0;
    queue->tail = 0;
    queue->size = 0;
    queue->array = (int *)malloc(sizeof(int) * QUEUE_SIZE);
    if (queue->array == NULL) {
        free(queue);
        return NULL;
    }

    return queue;
}

void queue_destroy(queue_t *queue) {
    if (queue == NULL) {
        return;
    }

    free(queue->array);
    free(queue);
}

int queue_enqueue(queue_t *queue, int value) {
    if (queue == NULL) {
        return -1;
    }

    if (queue->size == QUEUE_SIZE) {
        return -1;
    }

    queue->array[queue->tail] = value;
    queue->tail = (queue->tail + 1) % QUEUE_SIZE;
    queue->size++;

    return 0;
}

int queue_dequeue(queue_t *queue, int *value) {
    if (queue == NULL) {
        return -1;
    }

    if (queue->size == 0) {
        return -1;
    }

    *value = queue->array[queue->head];
    queue->head = (queue->head + 1) % QUEUE_SIZE;
    queue->size--;

    return 0;
}

int queue_peek(queue_t *queue, int *value) {
    if (queue == NULL) {
        return -1;
    }

    if (queue->size == 0) {
        return -1;
    }

    *value = queue->array[queue->head];

    return 0;
}

int queue_size(queue_t *queue) {
    if (queue == NULL) {
        return -1;
    }

    return queue->size;
}

int main() {
    queue_t *queue = queue_create();
    if (queue == NULL) {
        printf("Error creating queue.\n");
        return -1;
    }

    for (int i = 0; i < QUEUE_SIZE; i++) {
        if (queue_enqueue(queue, i) != 0) {
            printf("Error enqueueing value %d.\n", i);
            queue_destroy(queue);
            return -1;
        }
    }

    for (int i = 0; i < QUEUE_SIZE; i++) {
        int value;
        if (queue_dequeue(queue, &value) != 0) {
            printf("Error dequeueing value.\n");
            queue_destroy(queue);
            return -1;
        }

        printf("Dequeued value: %d\n", value);
    }

    queue_destroy(queue);

    return 0;
}