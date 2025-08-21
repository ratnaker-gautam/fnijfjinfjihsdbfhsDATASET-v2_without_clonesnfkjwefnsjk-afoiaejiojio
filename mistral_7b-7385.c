//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUEUE_SIZE 10

typedef struct {
    int items[MAX_QUEUE_SIZE];
    int front;
    int rear;
} CircularQueue;

void initQueue(CircularQueue *queue) {
    queue->front = 0;
    queue->rear = 0;
}

int isFull(CircularQueue *queue) {
    return (queue->rear + 1) % MAX_QUEUE_SIZE == queue->front;
}

int isEmpty(CircularQueue *queue) {
    return queue->front == queue->rear;
}

void enqueue(CircularQueue *queue, int item) {
    if (isFull(queue)) {
        printf("Error: Queue is full.\n");
        return;
    }

    queue->rear = (queue->rear + 1) % MAX_QUEUE_SIZE;
    queue->items[queue->rear] = item;
}

int dequeue(CircularQueue *queue) {
    if (isEmpty(queue)) {
        printf("Error: Queue is empty.\n");
        return -1;
    }

    int item = queue->items[queue->front];
    queue->front = (queue->front + 1) % MAX_QUEUE_SIZE;
    return item;
}

int peek(CircularQueue *queue) {
    if (isEmpty(queue)) {
        printf("Error: Queue is empty.\n");
        return -1;
    }

    return queue->items[queue->front];
}

void printQueue(CircularQueue *queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty.\n");
        return;
    }

    int i = queue->front;
    printf("Queue: ");
    do {
        printf("%d ", queue->items[i]);
        i = (i + 1) % MAX_QUEUE_SIZE;
    } while (i != queue->rear);
    printf("\n");
}

int main() {
    CircularQueue queue;
    initQueue(&queue);

    printf("Enqueueing items: 1, 2, 3, 4, 5\n");
    enqueue(&queue, 1);
    enqueue(&queue, 2);
    enqueue(&queue, 3);
    enqueue(&queue, 4);
    enqueue(&queue, 5);

    printf("Printing queue: ");
    printQueue(&queue);

    printf("Dequeueing item: %d\n", dequeue(&queue));
    printf("Printing queue: ");
    printQueue(&queue);

    printf("Peeking item: %d\n", peek(&queue));
    printf("Printing queue: ");
    printQueue(&queue);

    printf("Enqueueing item: 6\n");
    enqueue(&queue, 6);
    printf("Printing queue: ");
    printQueue(&queue);

    return 0;
}