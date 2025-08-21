//GEMINI-pro DATASET v1.0 Category: Queue Implementation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

#define QUEUE_SIZE 100

// Define the queue structure
typedef struct Queue {
    int front, rear;
    int items[QUEUE_SIZE];
} Queue;

// Initialize the queue
void initializeQueue(Queue *queue) {
    queue->front = -1;
    queue->rear = -1;
}

// Check if the queue is empty
int isEmptyQueue(Queue *queue) {
    return (queue->front == -1 || queue->rear == -1);
}

// Check if the queue is full
int isFullQueue(Queue *queue) {
    return ((queue->rear + 1) % QUEUE_SIZE == queue->front);
}

// Enqueue an item to the queue
void enqueue(Queue *queue, int item) {
    if (isFullQueue(queue)) {
        printf("Queue is full!\n");
        return;
    }

    if (queue->front == -1) {
        queue->front = 0;
    }

    queue->rear = (queue->rear + 1) % QUEUE_SIZE;
    queue->items[queue->rear] = item;
}

// Dequeue an item from the queue
int dequeue(Queue *queue) {
    if (isEmptyQueue(queue)) {
        printf("Queue is empty!\n");
        return -1;
    }

    int item = queue->items[queue->front];

    if (queue->front == queue->rear) {
        queue->front = -1;
        queue->rear = -1;
    } else {
        queue->front = (queue->front + 1) % QUEUE_SIZE;
    }

    return item;
}

// Print the queue
void printQueue(Queue *queue) {
    if (isEmptyQueue(queue)) {
        printf("Queue is empty!\n");
        return;
    }

    int i = queue->front;

    do {
        printf("%d ", queue->items[i]);
        i = (i + 1) % QUEUE_SIZE;
    } while (i != queue->rear);

    printf("\n");
}

// Test the queue implementation
int main() {
    Queue queue;
    initializeQueue(&queue);

    enqueue(&queue, 1);
    enqueue(&queue, 2);
    enqueue(&queue, 3);
    enqueue(&queue, 4);
    enqueue(&queue, 5);

    printQueue(&queue);

    dequeue(&queue);
    dequeue(&queue);

    printQueue(&queue);

    enqueue(&queue, 6);
    enqueue(&queue, 7);

    printQueue(&queue);

    return 0;
}