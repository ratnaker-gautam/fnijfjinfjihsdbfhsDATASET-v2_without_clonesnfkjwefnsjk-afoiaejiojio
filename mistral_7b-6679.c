//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#define MAX_QUEUE_SIZE 10

typedef struct queue {
    int data[MAX_QUEUE_SIZE];
    int rear;
    int front;
} Queue;

void queue_init(Queue *queue) {
    queue->front = 0;
    queue->rear = -1;
}

void queue_enqueue(Queue *queue, int data) {
    if (queue_is_full(queue)) {
        printf("Queue is full! Cannot enqueue %d.\n", data);
        return;
    }
    if (queue->rear == -1) {
        queue->rear = 0;
    }
    queue->data[++queue->rear] = data;
}

int queue_dequeue(Queue *queue) {
    if (queue_is_empty(queue)) {
        printf("Queue is empty! Cannot dequeue.\n");
        return -1;
    }
    int dequeued_data = queue->data[queue->front];
    if (queue->front == MAX_QUEUE_SIZE - 1) {
        queue->front = 0;
    } else {
        queue->front++;
    }
    return dequeued_data;
}

int queue_is_empty(Queue *queue) {
    return queue->front == queue->rear;
}

void queue_print(Queue *queue) {
    int i;
    if (queue_is_empty(queue)) {
        printf("Queue is empty.\n");
        return;
    }
    printf("Queue elements: ");
    for (i = queue->front; i != queue->rear; i = (i + 1) % MAX_QUEUE_SIZE) {
        printf("%d ", queue->data[i]);
    }
    printf("%d\n", queue->data[queue->rear]);
}

void queue_is_full(Queue *queue) {
    return (queue->rear + 1) % MAX_QUEUE_SIZE == queue->front;
}

int main() {
    Queue my_queue;
    queue_init(&my_queue);

    queue_enqueue(&my_queue, 5);
    queue_enqueue(&my_queue, 10);
    queue_enqueue(&my_queue, 15);

    queue_print(&my_queue);

    int dequeued_data = queue_dequeue(&my_queue);
    printf("Dequeued %d.\n", dequeued_data);

    queue_print(&my_queue);

    queue_enqueue(&my_queue, 20);
    queue_print(&my_queue);

    return 0;
}