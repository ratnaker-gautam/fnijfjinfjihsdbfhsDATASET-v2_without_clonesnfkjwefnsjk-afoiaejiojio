//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_QUEUE_SIZE 10
#define NUM_PRODUCERS 2
#define NUM_CONSUMERS 3
#define NUM_ITEMS 20

typedef struct {
    int buffer[MAX_QUEUE_SIZE];
    int front, rear, count;
    pthread_mutex_t mutex;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
} Queue;

Queue queue;

void initialize_queue(Queue *q) {
    q->front = 0;
    q->rear = 0;
    q->count = 0;
    pthread_mutex_init(&q->mutex, NULL);
    pthread_cond_init(&q->not_empty, NULL);
    pthread_cond_init(&q->not_full, NULL);
}

void enqueue(Queue *q, int item) {
    pthread_mutex_lock(&q->mutex);
    while (q->count == MAX_QUEUE_SIZE) { // Full queue
        pthread_cond_wait(&q->not_full, &q->mutex);
    }
    q->buffer[q->rear] = item;
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    q->count++;
    pthread_cond_signal(&q->not_empty);
    pthread_mutex_unlock(&q->mutex);
}

int dequeue(Queue *q) {
    int item;
    pthread_mutex_lock(&q->mutex);
    while (q->count == 0) { // Empty queue
        pthread_cond_wait(&q->not_empty, &q->mutex);
    }
    item = q->buffer[q->front];
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    q->count--;
    pthread_cond_signal(&q->not_full);
    pthread_mutex_unlock(&q->mutex);
    return item;
}

void* producer(void* arg) {
    int id = *((int*) arg);
    for (int i = 0; i < NUM_ITEMS; i++) {
        printf("Producer %d: producing %d\n", id, i);
        enqueue(&queue, i);
        sleep(rand() % 2); // Random sleep to simulate production time.
    }
    return NULL;
}

void* consumer(void* arg) {
    int id = *((int*) arg);
    for (int i = 0; i < NUM_ITEMS; i++) {
        int item = dequeue(&queue);
        printf("Consumer %d: consuming %d\n", id, item);
        sleep(rand() % 3); // Random sleep to simulate consumption time.
    }
    return NULL;
}

int main() {
    srand(time(NULL)); // Seed random number generator
    pthread_t producers[NUM_PRODUCERS];
    pthread_t consumers[NUM_CONSUMERS];
    int producer_ids[NUM_PRODUCERS], consumer_ids[NUM_CONSUMERS];

    initialize_queue(&queue);

    // Create producer threads.
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        producer_ids[i] = i + 1;
        pthread_create(&producers[i], NULL, producer, &producer_ids[i]);
    }

    // Create consumer threads.
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        consumer_ids[i] = i + 1;
        pthread_create(&consumers[i], NULL, consumer, &consumer_ids[i]);
    }

    // Wait for producer threads to finish.
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        pthread_join(producers[i], NULL);
    }

    // Wait for consumer threads to finish.
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        pthread_join(consumers[i], NULL);
    }

    // Cleanup
    pthread_mutex_destroy(&queue.mutex);
    pthread_cond_destroy(&queue.not_empty);
    pthread_cond_destroy(&queue.not_full);
    
    return 0;
}