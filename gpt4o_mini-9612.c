//GPT-4o-mini DATASET v1.0 Category: Queue Implementation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX 100 // Maximum size of the queue

typedef struct {
    int items[MAX];
    int front;
    int rear;
    pthread_mutex_t lock; // Mutex for thread safety
} Queue;

void initQueue(Queue *q) {
    q->front = -1;
    q->rear = -1;
    pthread_mutex_init(&q->lock, NULL); // Initialize the mutex
}

int isFull(Queue *q) {
    return (q->rear + 1) % MAX == q->front;
}

int isEmpty(Queue *q) {
    return q->front == -1;
}

void enqueue(Queue *q, int value) {
    pthread_mutex_lock(&q->lock); // Acquire the lock

    if (isFull(q)) {
        printf("Queue is full. Cannot enqueue %d.\n", value);
    } else {
        if (isEmpty(q)) {
            q->front = 0;
        }
        q->rear = (q->rear + 1) % MAX;
        q->items[q->rear] = value;
        printf("Enqueued: %d\n", value);
    }

    pthread_mutex_unlock(&q->lock); // Release the lock
}

int dequeue(Queue *q) {
    pthread_mutex_lock(&q->lock); // Acquire the lock

    if (isEmpty(q)) {
        printf("Queue is empty. Cannot dequeue.\n");
        pthread_mutex_unlock(&q->lock); // Release the lock
        return -1; // Return -1 to indicate failure
    } else {
        int item = q->items[q->front];
        if (q->front == q->rear) {
            q->front = -1;
            q->rear = -1; // Queue is now empty
        } else {
            q->front = (q->front + 1) % MAX;
        }
        printf("Dequeued: %d\n", item);
        pthread_mutex_unlock(&q->lock); // Release the lock
        return item;
    }
}

void displayQueue(Queue *q) {
    pthread_mutex_lock(&q->lock); // Acquire the lock

    if (isEmpty(q)) {
        printf("Queue is empty.\n");
    } else {
        printf("Queue contents: ");
        for (int i = 0; i < MAX; i++) {
            if ((q->front <= q->rear && i >= q->front && i <= q->rear) || 
                (q->front > q->rear && (i >= q->front || i <= q->rear))) {
                printf("%d ", q->items[i]);
            }
        }
        printf("\n");
    }

    pthread_mutex_unlock(&q->lock); // Release the lock
}

void freeQueue(Queue *q) {
    pthread_mutex_destroy(&q->lock); // Destroy the mutex
}

int main() {
    Queue q;
    initQueue(&q);

    enqueue(&q, 5);
    enqueue(&q, 10);
    enqueue(&q, 15);
    
    displayQueue(&q);
    
    dequeue(&q);
    dequeue(&q);
    
    displayQueue(&q);
    
    enqueue(&q, 20);
    enqueue(&q, 25);
    
    displayQueue(&q);
    
    dequeue(&q);
    dequeue(&q);
    dequeue(&q); // Attempt to dequeue from an empty queue
    
    freeQueue(&q);
    return 0;
}