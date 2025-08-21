//Falcon-180B DATASET v1.0 Category: Queue Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_QUEUE_SIZE 1000

typedef struct {
    int data;
    int id;
} QueueItem;

typedef struct {
    QueueItem items[MAX_QUEUE_SIZE];
    int front;
    int rear;
    int count;
} Queue;

/* Initialize the queue */
void init_queue(Queue *q) {
    q->front = -1;
    q->rear = -1;
    q->count = 0;
}

/* Add an item to the back of the queue */
void enqueue(Queue *q, int data, int id) {
    if (q->count == MAX_QUEUE_SIZE) {
        printf("Queue is full!\n");
        return;
    }

    if (q->rear == -1) {
        q->front = 0;
    }

    q->rear++;
    q->items[q->rear].data = data;
    q->items[q->rear].id = id;
    q->count++;
}

/* Remove an item from the front of the queue */
void dequeue(Queue *q) {
    if (q->count == 0) {
        printf("Queue is empty!\n");
        return;
    }

    if (q->front == -1) {
        q->rear = -1;
        q->front = 0;
    } else if (q->front == q->rear) {
        q->front = -1;
        q->rear = -1;
    } else {
        q->front++;
    }

    q->count--;
}

/* Print the contents of the queue */
void print_queue(Queue *q) {
    if (q->count == 0) {
        printf("Queue is empty!\n");
        return;
    }

    printf("Queue: ");
    for (int i = q->front; i <= q->rear; i++) {
        printf("[%d, %d] ", q->items[i].data, q->items[i].id);
    }
    printf("\n");
}

/* Main function */
int main() {
    Queue q;
    init_queue(&q);

    enqueue(&q, 1, 1);
    enqueue(&q, 2, 2);
    enqueue(&q, 3, 3);
    print_queue(&q);

    dequeue(&q);
    dequeue(&q);
    enqueue(&q, 4, 4);
    print_queue(&q);

    return 0;
}