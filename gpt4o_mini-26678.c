//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 10
#define NAME_LENGTH 30

// Structure to represent a bag
typedef struct {
    int id;
    char owner[NAME_LENGTH];
    int priority; // Lower number indicates higher priority
} Bag;

// Queue structure for baggage
typedef struct {
    Bag bags[MAX_BAGS];
    int front;
    int rear;
    int count;
} BaggageQueue;

BaggageQueue loadQueue;
sem_t loadSem;
sem_t unloadSem;

// Function to initialize the baggage queue
void initQueue(BaggageQueue *q) {
    q->front = 0;
    q->rear = 0;
    q->count = 0;
}

// Function to check if the queue is empty
int isEmpty(BaggageQueue *q) {
    return q->count == 0;
}

// Function to enqueue a bag
void enqueue(BaggageQueue *q, Bag bag) {
    if (q->count < MAX_BAGS) {
        q->bags[q->rear] = bag;
        q->rear = (q->rear + 1) % MAX_BAGS;
        q->count++;
        printf("Bag %d checked in by %s.\n", bag.id, bag.owner);
    } else {
        printf("Baggage queue is full. Cannot check in bag %d.\n", bag.id);
    }
}

// Function to dequeue a bag
Bag dequeue(BaggageQueue *q) {
    Bag bag = {0};
    if (!isEmpty(q)) {
        bag = q->bags[q->front];
        q->front = (q->front + 1) % MAX_BAGS;
        q->count--;
    } else {
        printf("Baggage queue is empty!\n");
    }
    return bag;
}

// Function to simulate loading baggage
void *loader(void *arg) {
    while (1) {
        sem_wait(&loadSem);
        Bag bag = dequeue(&loadQueue);
        if (bag.id != 0) { // If valid bag
            printf("Loading bag %d for flight.\n", bag.id);
            sleep(1); // Simulate time taken to load
            printf("Bag %d loaded successfully.\n", bag.id);
        }
        sem_post(&unloadSem);
    }
}

// Function to simulate unloading baggage
void *unloader(void *arg) {
    while (1) {
        sem_wait(&unloadSem);
        // In a real scenario, you might process unloaded bags
        printf("Unloading bag...\n");
        sleep(2); // Simulate time taken to unload
    }
}

// Main function
int main() {
    pthread_t loader_thread, unloader_thread;

    // Initialize the baggage queue and semaphores
    initQueue(&loadQueue);
    sem_init(&loadSem, 0, 0);
    sem_init(&unloadSem, 0, 0);

    // Create loader and unloader threads
    pthread_create(&loader_thread, NULL, loader, NULL);
    pthread_create(&unloader_thread, NULL, unloader, NULL);

    // Simulate checking in bags
    for (int i = 1; i <= 15; i++) {
        Bag bag;
        bag.id = i;
        snprintf(bag.owner, NAME_LENGTH, "Passenger %d", i);
        bag.priority = rand() % 5; // Random priority between 0-4

        enqueue(&loadQueue, bag);
        sem_post(&loadSem); // Signal the loader that a bag has been added

        sleep(1); // Simulate time between checks
    }

    // Join the threads (this will not return due to infinite loop in loader and unloader)
    pthread_join(loader_thread, NULL);
    pthread_join(unloader_thread, NULL);

    // Clean up semaphores (though this will not reach because of infinite loop)
    sem_destroy(&loadSem);
    sem_destroy(&unloadSem);

    return 0;
}