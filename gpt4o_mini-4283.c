//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_BAGGAGE 10
#define NUM_CONVEYORS 3
#define NUM_DESTINATIONS 5

sem_t conveyor_belts[NUM_CONVEYORS];
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

typedef struct {
    int id;
    int destination;
} Baggage;

Baggage baggage[NUM_BAGGAGE];

void* baggage_handler(void* arg) {
    int id = *((int*)arg);
    int processing_time;

    while (1) {
        // Generate a random baggage destination and processing time
        baggage[id].destination = rand() % NUM_DESTINATIONS;
        processing_time = rand() % 3 + 1; // Random processing time between 1 and 3 seconds

        // Simulate retrieving baggage
        printf("Handler %d is processing baggage %d for destination %d\n", id, baggage[id].id, baggage[id].destination);
        sleep(processing_time);

        // Signal that the baggage is ready to go to conveyor
        int conveyor_id = rand() % NUM_CONVEYORS;
        sem_wait(&conveyor_belts[conveyor_id]);
        
        pthread_mutex_lock(&mutex);
        printf("Handler %d is placing baggage %d on conveyor %d\n", id, baggage[id].id, conveyor_id);
        pthread_mutex_unlock(&mutex);
        
        sleep(1); // Simulate the placement time
        sem_post(&conveyor_belts[conveyor_id]); // Release the conveyor
        printf("Handler %d has released baggage %d on conveyor %d\n", id, baggage[id].id, conveyor_id);
        
        // Simulate baggage processing after placement
        sleep(rand() % 3 + 1); // Random processing time before the next baggage
    }

    return NULL;
}

void* conveyor_handler(void* arg) {
    int conveyor_id = *((int*)arg);

    while (1) {
        sem_wait(&conveyor_belts[conveyor_id]);

        pthread_mutex_lock(&mutex);
        printf("Conveyor %d is loading baggage...\n", conveyor_id);
        pthread_mutex_unlock(&mutex);

        sleep(rand() % 2 + 1); // Simulate loading time for the baggage

        pthread_mutex_lock(&mutex);
        printf("Conveyor %d has finished loading baggage\n", conveyor_id);
        pthread_mutex_unlock(&mutex);

        sem_post(&conveyor_belts[conveyor_id]); // Allow next baggage
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t handlers[NUM_BAGGAGE];
    pthread_t conveyors[NUM_CONVEYORS];
    int handler_ids[NUM_BAGGAGE];
    int conveyor_ids[NUM_CONVEYORS];

    // Initialize semaphores for conveyor belts
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        sem_init(&conveyor_belts[i], 0, 1); // Set semaphore to allow one baggage at a time
    }

    // Initialize baggage and create handler threads
    for (int i = 0; i < NUM_BAGGAGE; i++) {
        baggage[i].id = i + 1;
        handler_ids[i] = i;
        pthread_create(&handlers[i], NULL, baggage_handler, &handler_ids[i]);
    }

    // Create conveyor threads
    for (int j = 0; j < NUM_CONVEYORS; j++) {
        conveyor_ids[j] = j;
        pthread_create(&conveyors[j], NULL, conveyor_handler, &conveyor_ids[j]);
    }

    // Wait for handler threads to finish
    for (int i = 0; i < NUM_BAGGAGE; i++) {
        pthread_join(handlers[i], NULL);
    }

    // Cleanup
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_cancel(conveyors[i]); // Cancel conveyor operation threads
        sem_destroy(&conveyor_belts[i]); // Destroy the semaphore
    }

    pthread_mutex_destroy(&mutex);
    return 0;
}