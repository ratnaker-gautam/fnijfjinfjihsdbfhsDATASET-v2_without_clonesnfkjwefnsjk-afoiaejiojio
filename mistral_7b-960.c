//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>

#define QUEUE_ERROR -1
#define QUEUE_SUCCESS 0

typedef struct Queue {
    int size;
    int top;
    int capacity;
    int* elements;
} Queue;

void queue_init(Queue* queue, int size) {
    queue->size = size;
    queue->top = -1;
    queue->capacity = size;
    queue->elements = malloc(queue->capacity * sizeof(int));
    if (queue->elements == NULL) {
        fprintf(stderr, "Failed to allocate memory for queue\n");
        queue->capacity = QUEUE_ERROR;
    }
}

bool queue_is_full(Queue* queue) {
    return queue->top == queue->capacity - 1;
}

bool queue_is_empty(Queue* queue) {
    return queue->top == -1;
}

void queue_enqueue(Queue* queue, int element) {
    if (queue_is_full(queue)) {
        fprintf(stderr, "Queue is full, cannot add element %d\n", element);
        return;
    }
    queue->elements[++queue->top] = element;
}

int queue_dequeue(Queue* queue) {
    if (queue_is_empty(queue)) {
        fprintf(stderr, "Queue is empty, cannot remove element\n");
        return QUEUE_ERROR;
    }
    return queue->elements[queue->top--];
}

void queue_print(Queue* queue) {
    printf("Queue: [");
    for (int i = 0; i <= queue->top; i++) {
        printf("%d", queue->elements[i]);
        if (i != queue->top) {
            printf(", ");
        }
    }
    printf("]\n");
}

void queue_destroy(Queue* queue) {
    free(queue->elements);
    queue->capacity = QUEUE_ERROR;
}

int main() {
    Queue queue;
    queue_init(&queue, 5);

    queue_enqueue(&queue, 1);
    queue_enqueue(&queue, 2);
    queue_enqueue(&queue, 3);
    queue_enqueue(&queue, 4);
    queue_enqueue(&queue, 5);

    queue_print(&queue);

    int removed = queue_dequeue(&queue);
    printf("Removed element: %d\n", removed);

    queue_print(&queue);

    queue_enqueue(&queue, 6);
    queue_print(&queue);

    queue_destroy(&queue);

    return 0;
}