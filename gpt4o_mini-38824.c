//GPT-4o-mini DATASET v1.0 Category: Queue Implementation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define MAX 5  // Maximum size of the queue

// Queue structure
typedef struct {
    int items[MAX];
    int front;
    int rear;
    pthread_mutex_t lock;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
} Queue;

// Queue functions
void initQueue(Queue* q) {
    q->front = -1;
    q->rear = -1;
    pthread_mutex_init(&q->lock, NULL);
    pthread_cond_init(&q->not_empty, NULL);
    pthread_cond_init(&q->not_full, NULL);
}

int isFull(Queue* q) {
    return (q->rear + 1) % MAX == q->front;
}

int isEmpty(Queue* q) {
    return q->front == -1;
}

void enqueue(Queue* q, int value) {
    pthread_mutex_lock(&q->lock);
    
    while (isFull(q)) {
        pthread_cond_wait(&q->not_full, &q->lock); // Wait until there's space
    }
    
    if (isEmpty(q)) {
        q->front = 0;
    }
    q->rear = (q->rear + 1) % MAX;
    q->items[q->rear] = value;
    printf("Enqueued: %d\n", value);
    
    pthread_cond_signal(&q->not_empty); // Signal that the queue is not empty
    pthread_mutex_unlock(&q->lock);
}

int dequeue(Queue* q) {
    pthread_mutex_lock(&q->lock);

    while (isEmpty(q)) {
        pthread_cond_wait(&q->not_empty, &q->lock); // Wait until there's an item
    }
    
    int item = q->items[q->front];
    if (q->front == q->rear) {
        q->front = q->rear = -1; // Queue is now empty
    } else {
        q->front = (q->front + 1) % MAX;
    }
    
    printf("Dequeued: %d\n", item);
    
    pthread_cond_signal(&q->not_full); // Signal that the queue is not full
    pthread_mutex_unlock(&q->lock);
    return item;
}

// Global queue
Queue queue;

// Producer function
void* producer(void* arg) {
    for (int i = 0; i < 10; i++) {
        enqueue(&queue, i);
        sleep(1); // Simulate time taken to produce
    }
    return NULL;
}

// Consumer function
void* consumer(void* arg) {
    for (int i = 0; i < 10; i++) {
        dequeue(&queue);
        sleep(2); // Simulate time taken to consume
    }
    return NULL;
}

int main() {
    pthread_t prod, cons;

    initQueue(&queue);

    // Create producer and consumer threads
    pthread_create(&prod, NULL, producer, NULL);
    pthread_create(&cons, NULL, consumer, NULL);

    // Wait for threads to finish
    pthread_join(prod, NULL);
    pthread_join(cons, NULL);

    // Cleanup
    pthread_mutex_destroy(&queue.lock);
    pthread_cond_destroy(&queue.not_empty);
    pthread_cond_destroy(&queue.not_full);

    return 0;
}