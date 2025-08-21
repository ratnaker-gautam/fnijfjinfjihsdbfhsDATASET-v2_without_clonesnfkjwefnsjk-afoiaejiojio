//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define QUEUE_SIZE 10

typedef struct queue {
    int data[QUEUE_SIZE];
    int front;
    int rear;
} Queue;

void initializeQueue(Queue *queue) {
    queue->front = -1;
    queue->rear = -1;
}

int isFull(Queue *queue) {
    return (queue->rear + 1) % QUEUE_SIZE == queue->front;
}

int isEmpty(Queue *queue) {
    return queue->front == -1 && queue->rear == -1;
}

void enqueue(Queue *queue, int value) {
    if (isFull(queue)) {
        printf("Error: Queue is full.\n");
        return;
    }

    if (isEmpty(queue)) {
        queue->front = 0;
        queue->rear = 0;
    } else {
        queue->rear = (queue->rear + 1) % QUEUE_SIZE;
    }

    queue->data[queue->rear] = value;
}

int dequeue(Queue *queue) {
    int value;

    if (isEmpty(queue)) {
        printf("Error: Queue is empty.\n");
        return -1;
    }

    value = queue->data[queue->front];

    if (queue->rear == queue->front) {
        queue->front = -1;
        queue->rear = -1;
    } else {
        queue->front = (queue->front + 1) % QUEUE_SIZE;
    }

    return value;
}

void printQueue(Queue queue) {
    int i;

    if (isEmpty((&queue))) {
        printf("Error: Queue is empty.\n");
        return;
    }

    printf("Queue contents: ");

    for (i = queue.front; i != queue.rear; i = (i + 1) % QUEUE_SIZE) {
        printf("%d ", queue.data[i]);
    }

    printf("%d\n", queue.data[queue.rear]);
}

int main() {
    Queue queue;
    int i;

    initializeQueue(&queue);

    for (i = 0; i < QUEUE_SIZE; i++) {
        enqueue(&queue, i);
        printQueue(queue);
    }

    printf("Dequeued: ");

    for (i = 0; i < QUEUE_SIZE; i++) {
        printf("%d ", dequeue(&queue));
    }

    printQueue(queue);

    return 0;
}