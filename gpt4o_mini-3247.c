//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>
#include <time.h>

#define BAGS 10          // Total number of bags 
#define WORKERS 3        // Number of workers (threads)
#define QUEUE_SIZE 5     // Size of the baggage queue

typedef struct {
    int bags[QUEUE_SIZE];
    int front;
    int rear;
    sem_t empty;
    sem_t full;
    pthread_mutex_t mutex;
} BaggageQueue;

BaggageQueue queue;

void initialize_queue(BaggageQueue *q) {
    q->front = 0;
    q->rear = 0;
    sem_init(&q->empty, 0, QUEUE_SIZE);
    sem_init(&q->full, 0, 0);
    pthread_mutex_init(&q->mutex, NULL);
}

void destroy_queue(BaggageQueue *q) {
    sem_destroy(&q->empty);
    sem_destroy(&q->full);
    pthread_mutex_destroy(&q->mutex);
}

void enqueue(BaggageQueue *q, int baggage) {
    sem_wait(&q->empty);
    pthread_mutex_lock(&q->mutex);

    q->bags[q->rear] = baggage;
    q->rear = (q->rear + 1) % QUEUE_SIZE;
    printf("Enqueued baggage %d\n", baggage);

    pthread_mutex_unlock(&q->mutex);
    sem_post(&q->full);
}

int dequeue(BaggageQueue *q) {
    sem_wait(&q->full);
    pthread_mutex_lock(&q->mutex);

    int baggage = q->bags[q->front];
    q->front = (q->front + 1) % QUEUE_SIZE;
    printf("Dequeued baggage %d\n", baggage);

    pthread_mutex_unlock(&q->mutex);
    sem_post(&q->empty);
    return baggage;
}

void *baggage_handler(void *arg) {
    while (1) {
        int baggage = dequeue(&queue);
        printf("Processing baggage %d by thread %ld\n", baggage, pthread_self());
        sleep(rand() % 2 + 1); // Simulate processing time
    }
    return NULL;
}

void *baggage_arrival(void *arg) {
    for (int i = 1; i <= BAGS; i++) {
        enqueue(&queue, i);
        sleep(rand() % 3); // Simulate random arrival times
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t workers[WORKERS];
    pthread_t arrival_thread;

    initialize_queue(&queue);

    // Create worker threads
    for (int i = 0; i < WORKERS; i++) {
        pthread_create(&workers[i], NULL, baggage_handler, NULL);
    }

    // Create baggage arrival thread
    pthread_create(&arrival_thread, NULL, baggage_arrival, NULL);

    // Wait for the baggage arrival thread to finish
    pthread_join(arrival_thread, NULL);

    // Let workers finish processing remaining baggage before exiting
    for (int i = 0; i < WORKERS; i++) {
        pthread_cancel(workers[i]); 
    }

    // Wait for workers (cleanup)
    for (int i = 0; i < WORKERS; i++) {
        pthread_join(workers[i], NULL);
    }

    destroy_queue(&queue);
    return 0;
}