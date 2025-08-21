//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_QUEUE_SIZE 10

typedef struct {
    void *data[MAX_QUEUE_SIZE];
    size_t front;
    size_t rear;
} CircularQueue;

CircularQueue *cq_create() {
    CircularQueue *queue = malloc(sizeof(CircularQueue));
    if (queue == NULL) {
        perror("Error allocating memory for queue.");
        exit(EXIT_FAILURE);
    }

    queue->front = 0;
    queue->rear = 0;

    return queue;
}

bool cq_is_full(CircularQueue *queue) {
    return ((queue->rear + 1) % MAX_QUEUE_SIZE == queue->front);
}

bool cq_is_empty(CircularQueue *queue) {
    return (queue->front == queue->rear);
}

void cq_enqueue(CircularQueue *queue, void *data) {
    if (cq_is_full(queue)) {
        fprintf(stderr, "Error: Circular Queue is full.\n");
        return;
    }

    queue->rear = (queue->rear + 1) % MAX_QUEUE_SIZE;
    queue->data[queue->rear] = data;
}

void *cq_dequeue(CircularQueue *queue) {
    if (cq_is_empty(queue)) {
        fprintf(stderr, "Error: Circular Queue is empty.\n");
        return NULL;
    }

    void *data = queue->data[queue->front];
    queue->front = (queue->front + 1) % MAX_QUEUE_SIZE;

    return data;
}

void cq_destroy(CircularQueue *queue) {
    free(queue);
}

int main() {
    CircularQueue *queue = cq_create();

    char str1[10] = "Hello";
    char str2[10] = "World";

    cq_enqueue(queue, str1);
    cq_enqueue(queue, str2);

    printf("Front: %s\n", (char *)cq_dequeue(queue));
    printf("Front: %s\n", (char *)cq_dequeue(queue));

    cq_enqueue(queue, "Test");

    printf("Front: %s\n", (char *)cq_dequeue(queue));
    printf("Front: %s\n", (char *)cq_dequeue(queue));
    printf("Front: %s\n", (char *)cq_dequeue(queue));

    printf("Front: %s\n", (char *)cq_dequeue(queue)); // Queue is empty, prints an empty string

    cq_destroy(queue);

    return 0;
}