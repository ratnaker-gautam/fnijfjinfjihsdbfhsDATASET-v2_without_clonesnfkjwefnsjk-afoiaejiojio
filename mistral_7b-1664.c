//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_QUEUE_SIZE 10

typedef struct Queue {
    int front;
    int rear;
    int queue[MAX_QUEUE_SIZE];
} Queue;

void initQueue(Queue *queue) {
    queue->front = -1;
    queue->rear = -1;
}

bool isQueueFull(Queue *queue) {
    return (queue->rear + 1) % MAX_QUEUE_SIZE == queue->front;
}

bool isQueueEmpty(Queue *queue) {
    return queue->front == -1 && queue->rear == -1;
}

void enqueue(Queue *queue, int data) {
    if (isQueueFull(queue)) {
        printf("Queue is full. Cannot enqueue %d.\n", data);
        return;
    }

    if (queue->front == -1) {
        queue->front = 0;
    }

    queue->rear = (queue->rear + 1) % MAX_QUEUE_SIZE;
    queue->queue[queue->rear] = data;
}

int dequeue(Queue *queue) {
    if (isQueueEmpty(queue)) {
        printf("Queue is empty. Cannot dequeue.\n");
        return -1;
    }

    int data = queue->queue[queue->front];

    if (queue->front == queue->rear) {
        queue->front = -1;
        queue->rear = -1;
    } else {
        queue->front = (queue->front + 1) % MAX_QUEUE_SIZE;
    }

    return data;
}

void printQueue(Queue queue) {
    if (isQueueEmpty(&queue)) {
        printf("Queue is empty.\n");
        return;
    }

    printf("Queue: ");

    for (int i = queue.front; i != queue.rear; i = (i + 1) % MAX_QUEUE_SIZE) {
        printf("%d ", queue.queue[i]);
    }

    printf("%d\n", queue.queue[queue.rear]);
}

int main() {
    Queue queue;
    initQueue(&queue);

    enqueue(&queue, 5);
    enqueue(&queue, 10);
    enqueue(&queue, 15);

    printQueue(queue);

    int dequeuedData = dequeue(&queue);
    printf("Dequeued %d\n", dequeuedData);

    printQueue(queue);

    enqueue(&queue, 20);
    printQueue(queue);

    return 0;
}