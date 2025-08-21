//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#define MAX_BAGGAGE 10
#define QUEUE_SIZE 20

typedef struct {
    int id;
    char destination[50];
} Baggage;

typedef struct {
    Baggage queue[QUEUE_SIZE];
    int front;
    int rear;
    int count;
} BaggageQueue;

BaggageQueue baggageQueue;
pthread_mutex_t queueLock;
pthread_cond_t queueNotEmpty;
pthread_cond_t queueNotFull;

void initQueue() {
    baggageQueue.front = 0;
    baggageQueue.rear = 0;
    baggageQueue.count = 0;
}

int isQueueFull() {
    return baggageQueue.count == QUEUE_SIZE;
}

int isQueueEmpty() {
    return baggageQueue.count == 0;
}

void enqueue(Baggage baggage) {
    if (isQueueFull()) {
        printf("Queue is full! Waiting to add baggage...\n");
        pthread_cond_wait(&queueNotFull, &queueLock);
    }
    baggageQueue.queue[baggageQueue.rear] = baggage;
    baggageQueue.rear = (baggageQueue.rear + 1) % QUEUE_SIZE;
    baggageQueue.count++;
    printf("Baggage %d for %s added to queue.\n", baggage.id, baggage.destination);
    pthread_cond_signal(&queueNotEmpty);
}

Baggage dequeue() {
    Baggage baggage;
    if (isQueueEmpty()) {
        printf("Queue is empty! Waiting for baggage...\n");
        pthread_cond_wait(&queueNotEmpty, &queueLock);
    }
    baggage = baggageQueue.queue[baggageQueue.front];
    baggageQueue.front = (baggageQueue.front + 1) % QUEUE_SIZE;
    baggageQueue.count--;
    printf("Baggage %d for %s removed from queue.\n", baggage.id, baggage.destination);
    pthread_cond_signal(&queueNotFull);
    return baggage;
}

void* baggageArrival(void* arg) {
    for (int i = 0; i < MAX_BAGGAGE; i++) {
        Baggage newBaggage = {i + 1, "Airport_X"};
        pthread_mutex_lock(&queueLock);
        enqueue(newBaggage);
        pthread_mutex_unlock(&queueLock);
        sleep(rand() % 3);  // Simulate time taken for baggage arrival
    }
    return NULL;
}

void* baggageDeparture(void* arg) {
    for (int i = 0; i < MAX_BAGGAGE; i++) {
        pthread_mutex_lock(&queueLock);
        Baggage readyBaggage = dequeue();
        pthread_mutex_unlock(&queueLock);
        sleep(rand() % 2);  // Simulate time taken for baggage departing
    }
    return NULL;
}

int main() {
    pthread_t arrivalThread, departureThread;
    pthread_mutex_init(&queueLock, NULL);
    pthread_cond_init(&queueNotEmpty, NULL);
    pthread_cond_init(&queueNotFull, NULL);
    initQueue();

    printf("Starting baggage handling simulation...\n");

    // Create threads for arrivals and departures
    pthread_create(&arrivalThread, NULL, baggageArrival, NULL);
    pthread_create(&departureThread, NULL, baggageDeparture, NULL);

    // Wait for both threads to finish
    pthread_join(arrivalThread, NULL);
    pthread_join(departureThread, NULL);

    // Clean up
    pthread_mutex_destroy(&queueLock);
    pthread_cond_destroy(&queueNotEmpty);
    pthread_cond_destroy(&queueNotFull);
    
    printf("Baggage handling simulation completed.\n");
    return 0;
}