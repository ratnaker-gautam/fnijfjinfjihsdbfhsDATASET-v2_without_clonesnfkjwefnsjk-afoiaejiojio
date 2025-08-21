//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUEUE_SIZE 10

typedef struct {
    int data[MAX_QUEUE_SIZE];
    int rear;
    int front;
} CircleQueue;

void initQueue(CircleQueue *queue) {
    queue->rear = 0;
    queue->front = 0;
}

int isFull(CircleQueue *queue) {
    return ((queue->rear + 1) % MAX_QUEUE_SIZE == queue->front);
}

int isEmpty(CircleQueue *queue) {
    return (queue->rear == queue->front);
}

void enqueue(CircleQueue *queue, int data) {
    if (isFull(queue)) {
        printf("Error: Queue is full!\n");
        return;
    }

    queue->data[queue->rear] = data;
    queue->rear = (queue->rear + 1) % MAX_QUEUE_SIZE;
}

int dequeue(CircleQueue *queue) {
    int data;

    if (isEmpty(queue)) {
        printf("Error: Queue is empty!\n");
        return -1;
    }

    data = queue->data[queue->front];
    queue->front = (queue->front + 1) % MAX_QUEUE_SIZE;

    return data;
}

void printQueue(CircleQueue queue) {
    int i;

    if (isEmpty(&queue)) {
        printf("Error: Queue is empty!\n");
        return;
    }

    printf("Queue contents: [");

    for (i = queue.front; i != queue.rear; i = (i + 1) % MAX_QUEUE_SIZE) {
        printf("%d, ", queue.data[i]);
    }

    printf("%d]\n", queue.data[queue.rear]);
}

int main() {
    CircleQueue queue;
    int i;

    initQueue(&queue);

    for (i = 0; i < 11; i++) {
        enqueue(&queue, i);

        if (i == 5) {
            printf("Shape shifting! Queue is now a stack.\n");
            while (!isEmpty(&queue)) {
                printf("%d ", dequeue(&queue));
            }
            printf("\n");

            initQueue(&queue);
        }
    }

    printQueue(queue);

    return 0;
}