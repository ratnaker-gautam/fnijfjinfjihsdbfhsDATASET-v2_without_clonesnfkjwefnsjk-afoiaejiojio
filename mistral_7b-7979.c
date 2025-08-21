//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define Q_SIZE 10

struct Queue {
    int data[Q_SIZE];
    int rear;
    int front;
};

void enqueue(struct Queue *q, int data) {
    if (q->rear == Q_SIZE - 1) {
        printf("Error: Queue is full.\n");
        return;
    }
    q->data[q->rear++] = data;
}

int dequeue(struct Queue *q) {
    if (q->front == Q_SIZE || q->front > q->rear) {
        printf("Error: Queue is empty.\n");
        return -1;
    }
    int data = q->data[q->front++];
    return data;
}

int front(struct Queue *q) {
    if (q->front == Q_SIZE || q->front > q->rear) {
        printf("Error: Queue is empty.\n");
        return -1;
    }
    return q->data[q->front];
}

int size(struct Queue *q) {
    if (q->front > q->rear) {
        return q->rear - q->front;
    } else {
        int diff = Q_SIZE + q->front - q->rear;
        return (q->rear < q->front) ? diff : (Q_SIZE - q->rear + q->front);
    }
}

int main() {
    struct Queue myQueue = {.rear = -1, .front = -1};

    printf("Enqueueing elements:\n");
    enqueue(&myQueue, 5);
    enqueue(&myQueue, 10);
    enqueue(&myQueue, 15);
    enqueue(&myQueue, 20);
    enqueue(&myQueue, 25);

    printf("\nQueue size: %d\n", size(&myQueue));
    printf("Front element: %d\n", front(&myQueue));

    printf("\nDequeueing elements:\n");
    int data;
    for (int i = 0; i < 5; i++) {
        data = dequeue(&myQueue);
        printf("Dequeued: %d\n", data);
    }

    printf("\nQueue size: %d\n", size(&myQueue));

    return 0;
}