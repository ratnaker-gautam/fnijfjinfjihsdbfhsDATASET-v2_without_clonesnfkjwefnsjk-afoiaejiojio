//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_BAGGAGE_HANDLERS 3
#define NUM_FLIGHTS 5
#define MAX_BAGS 10

sem_t empty, full;
pthread_mutex_t mutex;

int baggage_queue[MAX_BAGS];
int front = 0, rear = 0;

void* baggage_handler(void* id) {
    int handler_id = *(int*)id;
    while (1) {
        sem_wait(&full);
        pthread_mutex_lock(&mutex);

        int bag = baggage_queue[front];
        front = (front + 1) % MAX_BAGS;
        printf("Handler %d picked up bag %d from the unloading area.\n", handler_id, bag);

        pthread_mutex_unlock(&mutex);
        sem_post(&empty);

        sleep(rand() % 3);  // Simulate time taken to move bag to the flight
        printf("Handler %d delivered bag %d to the correct flight.\n", handler_id, bag);
    }
    return NULL;
}

void* baggage_loader(void* args) {
    for (int i = 0; i < NUM_FLIGHTS * 10; i++) { // Load bags for multiple flights
        sem_wait(&empty);
        pthread_mutex_lock(&mutex);

        baggage_queue[rear] = i + 1; // Assign a bag number
        printf("Loaded bag %d into the unloading area.\n", baggage_queue[rear]);
        rear = (rear + 1) % MAX_BAGS;

        pthread_mutex_unlock(&mutex);
        sem_post(&full);
        
        sleep(rand() % 2);  // Simulate time taken to load a bag
    }
    return NULL;
}

int main() {
    pthread_t handlers[NUM_BAGGAGE_HANDLERS], loader;
    int handler_ids[NUM_BAGGAGE_HANDLERS];
    
    sem_init(&empty, 0, MAX_BAGS); // Initially, queue is empty
    sem_init(&full, 0, 0);         // Initially, no bags are available
    pthread_mutex_init(&mutex, NULL);

    // Create baggage handlers
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        handler_ids[i] = i + 1;
        pthread_create(&handlers[i], NULL, baggage_handler, &handler_ids[i]);
    }

    // Create baggage loader
    pthread_create(&loader, NULL, baggage_loader, NULL);

    // Wait for the loader to finish
    pthread_join(loader, NULL);

    // Clean up
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_cancel(handlers[i]); // Terminate handlers after loader is done
    }

    // Cleanup semaphores and mutex
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    return 0;
}