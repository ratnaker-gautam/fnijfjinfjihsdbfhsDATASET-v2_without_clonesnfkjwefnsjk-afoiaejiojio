//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: optimized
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
    char flight[10];
    char status[20]; // pending, loaded, delivered
} Baggage;

Baggage baggageQueue[MAX_BAGS];
int front = 0, rear = 0;
sem_t semaphore;

void initBaggageQueue() {
    for (int i = 0; i < MAX_BAGS; i++) {
        baggageQueue[i].id = -1; // indicates empty slot
        strcpy(baggageQueue[i].status, "pending");
    }
}

int isQueueFull() {
    return (rear + 1) % MAX_BAGS == front;
}

int isQueueEmpty() {
    return front == rear;
}

void enqueueBaggage(Baggage bag) {
    if (!isQueueFull()) {
        baggageQueue[rear] = bag;
        rear = (rear + 1) % MAX_BAGS;
    }
}

Baggage dequeueBaggage() {
    if (!isQueueEmpty()) {
        Baggage bag = baggageQueue[front];
        front = (front + 1) % MAX_BAGS;
        return bag;
    }
    Baggage emptyBag = {-1, "", "empty"};
    return emptyBag;
}

void* baggageLoader(void* arg) {
    char* flight = (char*) arg;
    for (int i = 0; i < MAX_BAGS / 2; i++) {
        Baggage newBag;
        newBag.id = i;
        strcpy(newBag.flight, flight);
        strcpy(newBag.status, "loaded");

        sem_wait(&semaphore);
        enqueueBaggage(newBag);
        printf("Baggage %d for flight %s has been loaded.\n", newBag.id, flight);
        sem_post(&semaphore);
        sleep(1);
    }
    return NULL;
}

void* baggageDeliverer(void* arg) {
    for (int i = 0; i < MAX_BAGS / 2; i++) {
        sem_wait(&semaphore);
        if (!isQueueEmpty()) {
            Baggage bag = dequeueBaggage();
            if (bag.id != -1) {
                strcpy(bag.status, "delivered");
                printf("Baggage %d has been delivered from flight %s.\n", bag.id, bag.flight);
            }
        }
        sem_post(&semaphore);
        sleep(1);
    }
    return NULL;
}

int main() {
    initBaggageQueue();
    sem_init(&semaphore, 0, 1);

    pthread_t loaderThreads[MAX_FLIGHTS];
    pthread_t delivererThread;

    char* flights[] = {"FL001", "FL002", "FL003", "FL004", "FL005"};

    // Create baggage loader threads
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        pthread_create(&loaderThreads[i], NULL, baggageLoader, (void*)flights[i]);
    }

    // Create a baggage deliverer thread
    pthread_create(&delivererThread, NULL, baggageDeliverer, NULL);

    // Join threads
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        pthread_join(loaderThreads[i], NULL);
    }
    pthread_join(delivererThread, NULL);

    sem_destroy(&semaphore);
    return 0;
}