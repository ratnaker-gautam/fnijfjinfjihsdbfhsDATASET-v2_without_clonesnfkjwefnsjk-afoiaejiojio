//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_BAGGAGE_HANDLERS 3
#define NUM_BAGS 10
#define MAX_BAGGAGE_QUEUE 5

int baggageQueue[MAX_BAGGAGE_QUEUE];
int front = 0, rear = 0;
int itemCount = 0;
sem_t bagSemaphore;
pthread_mutex_t queueLock;

void enqueue(int bag) {
    if (itemCount != MAX_BAGGAGE_QUEUE) {
        baggageQueue[rear] = bag;
        rear = (rear + 1) % MAX_BAGGAGE_QUEUE;
        itemCount++;
    } else {
        printf("Queue is full! Unable to enqueue bag %d\n", bag);
    }
}

int dequeue() {
    if (itemCount != 0) {
        int bag = baggageQueue[front];
        front = (front + 1) % MAX_BAGGAGE_QUEUE;
        itemCount--;
        return bag;
    } else {
        printf("Queue is empty! Unable to dequeue.\n");
        return -1; // Indicates empty queue
    }
}

void *baggageHandler(void *handlerId) {
    int id = *((int*)handlerId);
    while (1) {
        sem_wait(&bagSemaphore);
        pthread_mutex_lock(&queueLock);

        int bag = dequeue();
        if (bag != -1) {
            printf("Handler %d is processing bag %d\n", id, bag);
            sleep(1); // Simulating time taken to handle bag
            printf("Handler %d finished processing bag %d\n", id, bag);
        }

        pthread_mutex_unlock(&queueLock);
        sem_post(&bagSemaphore);
        sleep(rand() % 3); // Random wait to simulate idle time
    }
    return NULL;
}

int main() {
    srand(time(NULL)); // Seed for random numbers
    pthread_t handlers[NUM_BAGGAGE_HANDLERS];
    int handlerIds[NUM_BAGGAGE_HANDLERS];

    // Initialize semaphore and mutex
    sem_init(&bagSemaphore, 0, 1);
    pthread_mutex_init(&queueLock, NULL);

    // Start baggage handlers
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        handlerIds[i] = i + 1;
        pthread_create(&handlers[i], NULL, baggageHandler, (void*)&handlerIds[i]);
    }

    // Simulate bags arriving at the airport
    for (int i = 0; i < NUM_BAGS; i++) {
        sleep(rand() % 2); // Random wait to simulate bag arrival
        pthread_mutex_lock(&queueLock);
        enqueue(i + 1);
        printf("Bag %d has arrived and is added to the queue.\n", i + 1);
        pthread_mutex_unlock(&queueLock);
        sem_post(&bagSemaphore);
    }

    // Let the handlers work for a while
    sleep(20);

    // Cleanup: This code isn't designed to gracefully stop threads, but we can join them for cleanup.
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_cancel(handlers[i]);
        pthread_join(handlers[i], NULL);
    }

    pthread_mutex_destroy(&queueLock);
    sem_destroy(&bagSemaphore);

    return 0;
}