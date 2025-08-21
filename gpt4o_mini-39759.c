//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 20
#define QUEUE_SIZE 10

typedef struct {
    char id[10];
} Bag;

typedef struct {
    Bag queue[QUEUE_SIZE];
    int front;
    int rear;
    int count;
    sem_t empty;
    sem_t full;
    pthread_mutex_t lock;
} BagQueue;

BagQueue bagQueue;

// Function prototypes
void* baggageArrivals(void* arg);
void* baggageHandlers(void* arg);
void initQueue(BagQueue* bq);
void enqueue(BagQueue* bq, Bag bag);
Bag dequeue(BagQueue* bq);
int isQueueFull(BagQueue* bq);
int isQueueEmpty(BagQueue* bq);

int main() {
    pthread_t arrivals, handlers;

    initQueue(&bagQueue);

    // Create threads for arrivals and handlers
    pthread_create(&arrivals, NULL, baggageArrivals, NULL);
    pthread_create(&handlers, NULL, baggageHandlers, NULL);

    // Wait for threads to finish
    pthread_join(arrivals, NULL);
    pthread_join(handlers, NULL);

    return 0;
}

// Initialize the baggage queue
void initQueue(BagQueue* bq) {
    bq->front = 0;
    bq->rear = -1;
    bq->count = 0;
    sem_init(&bq->empty, 0, QUEUE_SIZE);
    sem_init(&bq->full, 0, 0);
    pthread_mutex_init(&bq->lock, NULL);
}

// Check if the queue is full
int isQueueFull(BagQueue* bq) {
    return bq->count == QUEUE_SIZE;
}

// Check if the queue is empty
int isQueueEmpty(BagQueue* bq) {
    return bq->count == 0;
}

// Enqueue a bag into the queue
void enqueue(BagQueue* bq, Bag bag) {
    sem_wait(&bq->empty);
    pthread_mutex_lock(&bq->lock);
    
    bq->rear = (bq->rear + 1) % QUEUE_SIZE;
    bq->queue[bq->rear] = bag;
    bq->count++;
    
    printf("Bag %s has arrived and is queued.\n", bag.id);
    
    pthread_mutex_unlock(&bq->lock);
    sem_post(&bq->full);
}

// Dequeue a bag from the queue
Bag dequeue(BagQueue* bq) {
    sem_wait(&bq->full);
    pthread_mutex_lock(&bq->lock);

    Bag bag = bq->queue[bq->front];
    bq->front = (bq->front + 1) % QUEUE_SIZE;
    bq->count--;

    printf("Bag %s has been handled and sent to the conveyor belt.\n", bag.id);
    
    pthread_mutex_unlock(&bq->lock);
    sem_post(&bq->empty);
    
    return bag;
}

// Function simulating baggage arrivals
void* baggageArrivals(void* arg) {
    for (int i = 0; i < MAX_BAGS; i++) {
        Bag newBag;
        snprintf(newBag.id, sizeof(newBag.id), "BAG%02d", i + 1);
        enqueue(&bagQueue, newBag);
        sleep(rand() % 3); // Simulate random arrival time
    }
    return NULL;
}

// Function simulating baggage handling
void* baggageHandlers(void* arg) {
    for (int i = 0; i < MAX_BAGS; i++) {
        Bag handledBag = dequeue(&bagQueue);
        sleep(1); // Simulate handling time
    }
    return NULL;
}