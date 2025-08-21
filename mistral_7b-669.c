//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUEUE_SIZE 10

// Queue structure definition
typedef struct queue {
    int items[MAX_QUEUE_SIZE];
    int front;
    int rear;
} Queue;

// Initialize queue function
void initQueue(Queue *queue) {
    queue->front = -1;
    queue->rear = -1;
}

// Enqueue function
int enqueue(Queue *queue, int item) {
    if ((queue->rear + 1) % MAX_QUEUE_SIZE == queue->front) {
        printf("Queue is full. Cannot enqueue %d.\n", item);
        return -1;
    }

    queue->rear = (queue->rear + 1) % MAX_QUEUE_SIZE;
    queue->items[queue->rear] = item;

    if (queue->front == -1) {
        queue->front = queue->rear;
    }

    printf("Enqueued %d to the queue.\n", item);
    return 0;
}

// Dequeue function
int dequeue(Queue *queue) {
    if (queue->front == -1 || queue->front == queue->rear) {
        printf("Queue is empty. Cannot dequeue.\n");
        return -1;
    }

    int item = queue->items[queue->front];
    queue->front = (queue->front + 1) % MAX_QUEUE_SIZE;

    printf("Dequeued %d from the queue.\n", item);
    return item;
}

// Display queue function
void displayQueue(Queue queue) {
    int i;

    if (queue.front == -1) {
        printf("Queue is empty.\n");
        return;
    }

    printf("Queue: ");

    for (i = queue.front; i != queue.rear; i = (i + 1) % MAX_QUEUE_SIZE) {
        printf("%d ", queue.items[i]);
    }

    printf("%d\n", queue.items[queue.rear]);
}

int main() {
    Queue queue;
    initQueue(&queue);

    enqueue(&queue, 5);
    enqueue(&queue, 10);
    enqueue(&queue, 15);

    displayQueue(queue);

    dequeue(&queue);
    dequeue(&queue);

    enqueue(&queue, 20);

    displayQueue(queue);

    return 0;
}