//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#define QUEUE_SIZE 10

typedef struct {
    int front;
    int rear;
    int elements[QUEUE_SIZE];
} CircularQueue;

void initializeQueue(CircularQueue* queue) {
    queue->front = 0;
    queue->rear = -1;
}

bool isFull(CircularQueue* queue) {
    return ((queue->rear + 1) % QUEUE_SIZE == queue->front);
}

bool isEmpty(CircularQueue* queue) {
    return (queue->rear == -1);
}

void enqueue(CircularQueue* queue, int element) {
    if (isFull(queue)) {
        printf("Error: Queue is full.\n");
        return;
    }

    queue->rear = (queue->rear + 1) % QUEUE_SIZE;
    queue->elements[queue->rear] = element;
}

int dequeue(CircularQueue* queue) {
    if (isEmpty(queue)) {
        printf("Error: Queue is empty.\n");
        return -1;
    }

    int element = queue->elements[queue->front];
    queue->front = (queue->front + 1) % QUEUE_SIZE;
    return element;
}

int peek(CircularQueue* queue) {
    if (isEmpty(queue)) {
        printf("Error: Queue is empty.\n");
        return -1;
    }

    return queue->elements[queue->front];
}

int main() {
    CircularQueue queue;
    initializeQueue(&queue);

    enqueue(&queue, 1);
    enqueue(&queue, 2);
    enqueue(&queue, 3);
    enqueue(&queue, 4);

    printf("Peek: %d\n", peek(&queue));
    printf("Dequeue: %d\n", dequeue(&queue));

    initializeQueue(&queue);

    return 0;
}