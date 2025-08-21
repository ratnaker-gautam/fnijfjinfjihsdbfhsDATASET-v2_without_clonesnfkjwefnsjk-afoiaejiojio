//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 5
#define NUM_FLIGHTS 3

typedef struct {
    int id;
    int flight_number;
} Bag;

Bag baggage[MAX_BAGS];
sem_t empty_bags; // Semaphore for empty slots
sem_t full_bags;  // Semaphore for filled bags
pthread_mutex_t mutex; // Mutex for critical section

int bag_count = 0; // Current number of bags

void* baggage_loader(void* arg) {
    int flight_num = *((int*)arg);
    
    for (int i = 0; i < MAX_BAGS; i++) {
        Bag bag;
        bag.id = i + 1;
        bag.flight_number = flight_num;

        // Wait if there are no empty slots
        sem_wait(&empty_bags);
        pthread_mutex_lock(&mutex); // Start critical section

        // Loading the bag
        baggage[bag_count++] = bag;
        printf("Flight %d: Loaded bag %d\n", flight_num, bag.id);

        pthread_mutex_unlock(&mutex); // End critical section
        sem_post(&full_bags); // Signal that a bag has been loaded
        
        // Simulate the time taken to load a bag
        sleep(rand() % 2 + 1); // Random sleep between 1 to 2 seconds
    }
    
    return NULL;
}

void* baggage_unloader(void* arg) {
    int flight_num = *((int*)arg);
    
    for (int i = 0; i < MAX_BAGS; i++) {
        // Wait if there are no filled bags
        sem_wait(&full_bags);
        pthread_mutex_lock(&mutex); // Start critical section

        // Unloading the bag
        Bag bag = baggage[--bag_count];
        printf("Flight %d: Unloaded bag %d\n", flight_num, bag.id);

        pthread_mutex_unlock(&mutex); // End critical section
        sem_post(&empty_bags); // Signal that a slot is now empty
        
        // Simulate the time taken to unload a bag
        sleep(rand() % 2 + 1); // Random sleep between 1 to 2 seconds
    }
    
    return NULL;
}

int main() {
    pthread_t loaders[NUM_FLIGHTS];
    pthread_t unloaders[NUM_FLIGHTS];
    int flight_numbers[NUM_FLIGHTS] = {1, 2, 3};

    // Initialize semaphores and mutex
    sem_init(&empty_bags, 0, MAX_BAGS);
    sem_init(&full_bags, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    // Create loader threads
    for (int i = 0; i < NUM_FLIGHTS; i++) {
        pthread_create(&loaders[i], NULL, baggage_loader, &flight_numbers[i]);
    }

    // Create unloader threads
    for (int i = 0; i < NUM_FLIGHTS; i++) {
        pthread_create(&unloaders[i], NULL, baggage_unloader, &flight_numbers[i]);
    }

    // Wait for all loader threads to finish
    for (int i = 0; i < NUM_FLIGHTS; i++) {
        pthread_join(loaders[i], NULL);
    }

    // Wait for all unloader threads to finish
    for (int i = 0; i < NUM_FLIGHTS; i++) {
        pthread_join(unloaders[i], NULL);
    }

    // Clean up
    sem_destroy(&empty_bags);
    sem_destroy(&full_bags);
    pthread_mutex_destroy(&mutex);

    return 0;
}