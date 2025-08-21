//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define NUM_BAGGAGE 10
#define NUM_CONVEYORS 3

sem_t bag_count;
sem_t conveyor_empty;
sem_t conveyor_full;

int conveyor_belts[NUM_CONVEYORS] = {0}; // To hold baggage count per conveyor

void* baggage_handler(void* arg);
void* conveyor_handler(void* arg);
void initialize();

int main() {
    pthread_t baggage_threads[NUM_BAGGAGE];
    pthread_t conveyor_threads[NUM_CONVEYORS];
    srand(time(0));
    
    initialize();

    // Create threads for baggage handlers
    for (int i = 0; i < NUM_BAGGAGE; i++) {
        pthread_create(&baggage_threads[i], NULL, baggage_handler, NULL);
    }

    // Create threads for conveyor handlers
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_create(&conveyor_threads[i], NULL, conveyor_handler, (void*)(long)i);
    }

    // Wait for baggage threads to finish
    for (int i = 0; i < NUM_BAGGAGE; i++) {
        pthread_join(baggage_threads[i], NULL);
    }

    // Exit and cleanup
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_cancel(conveyor_threads[i]); // Cleanup conveyor threads
    }

    sem_destroy(&bag_count);
    sem_destroy(&conveyor_empty);
    sem_destroy(&conveyor_full);

    return 0;
}

void initialize() {
    sem_init(&bag_count, 0, 0);       // Initialize the baggage count semaphore
    sem_init(&conveyor_empty, 0, NUM_CONVEYORS); // Initialize conveyor empty semaphore
    sem_init(&conveyor_full, 0, 0);    // Initialize conveyor full semaphore
}

void* baggage_handler(void* arg) {
    int baggage_id = rand() % 100 + 1; // Unique baggage ID
    sleep(rand() % 2 + 1); // Simulate time taken to handle baggage
    
    printf("Baggage %d is ready to be loaded\n", baggage_id);

    // Wait until there's an available conveyor
    sem_wait(&conveyor_empty);  
    sem_wait(&bag_count); // Wait until a conveyor is free
    
    // Load baggage onto conveyor
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        if (conveyor_belts[i] < 2) { // Assume a conveyor can hold 2 bags.
            conveyor_belts[i]++;
            printf("Loading baggage %d on conveyor %d\n", baggage_id, i);
            break;
        }
    }

    sem_post(&conveyor_full); // Notify that a conveyor is now full
    sem_post(&bag_count); // Signal an available baggage
    return NULL;
}

void* conveyor_handler(void* arg) {
    long conveyor_id = (long)arg;
    
    while (1) {
        sem_wait(&conveyor_full); // Wait until the conveyor is full
        sleep(1); // Simulate the time to process baggage
        
        // Unload baggage from the conveyor
        if (conveyor_belts[conveyor_id] > 0) {
            conveyor_belts[conveyor_id]--;
            printf("Conveyor %ld is unloading a baggage\n", conveyor_id);
        }

        sem_post(&conveyor_empty); // Notify that the conveyor is now empty
    }
}