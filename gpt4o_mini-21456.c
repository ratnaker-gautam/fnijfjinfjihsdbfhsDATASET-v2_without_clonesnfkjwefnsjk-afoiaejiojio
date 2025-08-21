//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_BAGS 10
#define MAX_NAME_LENGTH 50

// Structure to hold baggage information
typedef struct Bag {
    int id;
    char owner[MAX_NAME_LENGTH];
} Bag;

// Queue to represent baggage handling
typedef struct Queue {
    Bag bags[MAX_BAGS];
    int front;
    int rear;
} Queue;

Queue baggageQueue;
pthread_mutex_t queueMutex;

void initQueue(Queue *q) {
    q->front = 0;
    q->rear = 0;
}

int isQueueFull(Queue *q) {
    return (q->rear + 1) % MAX_BAGS == q->front;
}

int isQueueEmpty(Queue *q) {
    return q->front == q->rear;
}

void enqueue(Queue *q, Bag bag) {
    if (!isQueueFull(q)) {
        q->bags[q->rear] = bag;
        q->rear = (q->rear + 1) % MAX_BAGS;
    } else {
        printf("Queue is full! Bag %d from %s cannot be added.\n", bag.id, bag.owner);
    }
}

Bag dequeue(Queue *q) {
    Bag bag;
    if (!isQueueEmpty(q)) {
        bag = q->bags[q->front];
        q->front = (q->front + 1) % MAX_BAGS;
    }
    return bag;
}

void *arrival(void *arg) {
    int id = *((int *)arg);
    Bag bag;

    // Simulate the creation of a new bag
    snprintf(bag.owner, MAX_NAME_LENGTH, "Owner_%d", id);
    bag.id = id;

    // Acquire lock and add bag to the queue
    pthread_mutex_lock(&queueMutex);
    enqueue(&baggageQueue, bag);
    printf("Bag %d from %s has arrived.\n", bag.id, bag.owner);
    pthread_mutex_unlock(&queueMutex);

    return NULL;
}

void *processing(void *arg) {
    while (1) {
        pthread_mutex_lock(&queueMutex);
        if (!isQueueEmpty(&baggageQueue)) {
            Bag bag = dequeue(&baggageQueue);
            pthread_mutex_unlock(&queueMutex);
            // Simulate processing time
            printf("Processing Bag %d from %s...\n", bag.id, bag.owner);
            sleep(2); // simulate a delay in processing
            printf("Bag %d has been processed and ready for delivery.\n", bag.id);
        } else {
            pthread_mutex_unlock(&queueMutex);
            sleep(1); // wait before checking the queue again
        }
    }
    return NULL;
}

int main() {
    pthread_t arrivalThreads[5];
    pthread_t processingThread;
    int bagIds[5];

    // Initialize the baggage queue and mutex
    initQueue(&baggageQueue);
    pthread_mutex_init(&queueMutex, NULL);

    // Create threads for bag arrivals
    for (int i = 0; i < 5; i++) {
        bagIds[i] = i + 1;
        pthread_create(&arrivalThreads[i], NULL, arrival, (void *)&bagIds[i]);
        sleep(1); // Stagger arrivals
    }

    // Create a thread for processing bags
    pthread_create(&processingThread, NULL, processing, NULL);

    // Join arrival threads
    for (int i = 0; i < 5; i++) {
        pthread_join(arrivalThreads[i], NULL);
    }

    // Since processing is infinite, we won't join it
    // Normally you would have a way to exit this loop
    sleep(10); // Let processing run for a while before exiting main
    return 0;
}