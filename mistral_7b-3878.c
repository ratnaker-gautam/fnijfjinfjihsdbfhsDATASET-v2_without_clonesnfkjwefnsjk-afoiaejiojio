//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define QUEUE_SIZE 100

typedef struct {
    int front;
    int rear;
    int data[QUEUE_SIZE];
} Queue;

void queue_init(Queue* q) {
    q->front = -1;
    q->rear = -1;
    memset(q->data, 0, QUEUE_SIZE * sizeof(int));
}

int queue_is_empty(Queue* q) {
    return q->front == -1 && q->rear == -1;
}

void queue_enqueue(Queue* q, int value) {
    if (q->rear == QUEUE_SIZE - 1 && q->front == 0) {
        printf("Surprise! The queue is full.\n");
        return;
    }

    if (q->rear == QUEUE_SIZE - 1) {
        q->rear = -1;
    } else {
        q->rear++;
    }

    q->data[q->rear] = value;

    if (q->front == -1) {
        q->front = 0;
    }
}

int queue_dequeue(Queue* q) {
    if (queue_is_empty(q)) {
        printf("Surprise! The queue is empty.\n");
        return -1;
    }

    int value = q->data[q->front];

    if (++q->front == QUEUE_SIZE) {
        q->front = 0;
    }

    return value;
}

int queue_size(Queue* q) {
    int size;

    if (q->front > q->rear) {
        size = q->rear + QUEUE_SIZE - q->front;
    } else {
        size = q->rear - q->front + 1;
    }

    return size;
}

int main() {
    Queue my_queue;
    queue_init(&my_queue);

    queue_enqueue(&my_queue, 1);
    queue_enqueue(&my_queue, 2);
    queue_enqueue(&my_queue, 3);

    printf("The queue size is %d.\n", queue_size(&my_queue));

    int value = queue_dequeue(&my_queue);
    printf("The dequeued value is %d.\n", value);

    queue_enqueue(&my_queue, 4);
    queue_enqueue(&my_queue, 5);

    printf("The queue size is %d.\n", queue_size(&my_queue));

    while (!queue_is_empty(&my_queue)) {
        value = queue_dequeue(&my_queue);
        printf("The dequeued value is %d.\n", value);
    }

    return 0;
}