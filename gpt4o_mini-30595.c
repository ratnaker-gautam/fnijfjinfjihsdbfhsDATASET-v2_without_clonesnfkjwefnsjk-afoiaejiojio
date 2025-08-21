//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 10
#define MAX_FLIGHTS 5

typedef struct {
    int id;
    char destination[30];
} Bag;

typedef struct {
    Bag bags[MAX_BAGS];
    int front;
    int rear;
} BagQueue;

BagQueue bagQueue;
sem_t bagSemaphore;
pthread_mutex_t queueMutex;

void initializeQueue(BagQueue *queue) {
    queue->front = 0;
    queue->rear = 0;
}

int isFull(BagQueue *queue) {
    return (queue->rear + 1) % MAX_BAGS == queue->front;
}

int isEmpty(BagQueue *queue) {
    return queue->front == queue->rear;
}

void enqueue(BagQueue *queue, Bag bag) {
    if (!isFull(queue)) {
        queue->bags[queue->rear] = bag;
        queue->rear = (queue->rear + 1) % MAX_BAGS;
    }
}

Bag dequeue(BagQueue *queue) {
    Bag bag;
    if (!isEmpty(queue)) {
        bag = queue->bags[queue->front];
        queue->front = (queue->front + 1) % MAX_BAGS;
    }
    return bag;
}

void* flightOperation(void *arg) {
    int flightId = *(int *)arg;
    for (int i = 0; i < 5; i++) {
        Bag bag;
        bag.id = flightId * 10 + i;
        snprintf(bag.destination, sizeof(bag.destination), "Destination %d", flightId);

        // Simulate baggage creation
        printf("Flight %d: Created bag id: %d for %s\n", flightId, bag.id, bag.destination);
        
        // Semaphores to control access to queue
        sem_wait(&bagSemaphore);
        pthread_mutex_lock(&queueMutex);
        enqueue(&bagQueue, bag);
        pthread_mutex_unlock(&queueMutex);
        sem_post(&bagSemaphore);

        sleep(rand() % 2 + 1);  // Simulate time taken to create bags
    }
    return NULL;
}

void* baggageHandler(void *arg) {
    while (1) {
        sem_wait(&bagSemaphore);
        pthread_mutex_lock(&queueMutex);
        if (!isEmpty(&bagQueue)) {
            Bag bag = dequeue(&bagQueue);
            printf("Handler: Delivering bag id: %d to %s\n", bag.id, bag.destination);
        }
        pthread_mutex_unlock(&queueMutex);
        sem_post(&bagSemaphore);
        sleep(rand() % 2 + 1);  // Simulate time taken to handle a bag
    }
    return NULL;
}

int main() {
    pthread_t flights[MAX_FLIGHTS];
    pthread_t handlerThread;
    int flightIds[MAX_FLIGHTS];

    initializeQueue(&bagQueue);
    sem_init(&bagSemaphore, 0, 1);
    pthread_mutex_init(&queueMutex, NULL);

    // Create flight threads
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        flightIds[i] = i + 1;  // Flight ID starting from 1
        pthread_create(&flights[i], NULL, flightOperation, &flightIds[i]);
    }

    // Create baggage handler thread
    pthread_create(&handlerThread, NULL, baggageHandler, NULL);

    // Join threads (in a real application, you'd have some termination conditions)
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        pthread_join(flights[i], NULL);
    }

    // Optional: To stop the handler thread (in a real application you'd implement a proper shutdown mechanism)
    pthread_cancel(handlerThread);
    pthread_join(handlerThread, NULL);

    pthread_mutex_destroy(&queueMutex);
    sem_destroy(&bagSemaphore);

    return 0;
}