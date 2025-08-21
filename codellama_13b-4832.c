//Code Llama-13B DATASET v1.0 Category: Queue Implementation ; Style: Linus Torvalds
/*
 * A simple queue implementation using a circular buffer
 */
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>

#define QUEUE_SIZE 10

typedef struct {
    int data[QUEUE_SIZE];
    int front;
    int rear;
} Queue;

void queue_init(Queue *queue) {
    queue->front = 0;
    queue->rear = 0;
}

bool queue_is_empty(Queue *queue) {
    return queue->front == queue->rear;
}

bool queue_is_full(Queue *queue) {
    return (queue->rear + 1) % QUEUE_SIZE == queue->front;
}

void queue_enqueue(Queue *queue, int value) {
    if (queue_is_full(queue)) {
        printf("Queue is full\n");
        return;
    }
    queue->data[queue->rear] = value;
    queue->rear = (queue->rear + 1) % QUEUE_SIZE;
}

int queue_dequeue(Queue *queue) {
    if (queue_is_empty(queue)) {
        printf("Queue is empty\n");
        return -1;
    }
    int value = queue->data[queue->front];
    queue->front = (queue->front + 1) % QUEUE_SIZE;
    return value;
}

int main() {
    Queue queue;
    queue_init(&queue);

    queue_enqueue(&queue, 1);
    queue_enqueue(&queue, 2);
    queue_enqueue(&queue, 3);
    queue_enqueue(&queue, 4);
    queue_enqueue(&queue, 5);
    queue_enqueue(&queue, 6);

    int value = queue_dequeue(&queue);
    printf("Dequeued value: %d\n", value);
    value = queue_dequeue(&queue);
    printf("Dequeued value: %d\n", value);
    value = queue_dequeue(&queue);
    printf("Dequeued value: %d\n", value);
    value = queue_dequeue(&queue);
    printf("Dequeued value: %d\n", value);
    value = queue_dequeue(&queue);
    printf("Dequeued value: %d\n", value);
    value = queue_dequeue(&queue);
    printf("Dequeued value: %d\n", value);

    return 0;
}