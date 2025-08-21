//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: distributed
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdbool.h>
#include <unistd.h>

#define NUM_BAGS 100
#define NUM_CONVEYORS 5
#define NUM_LOADERS 3
#define NUM_UNLOADERS 3

// Semaphores for synchronization
sem_t baggage_sem;
sem_t loader_sem[NUM_LOADERS];
sem_t unloader_sem[NUM_UNLOADERS];
sem_t conveyor_lock[NUM_CONVEYORS];
sem_t conveyor_bag_count[NUM_CONVEYORS];

// Baggage structure
typedef struct {
    int id;
    int destination;
} baggage_t;

// Conveyor belt structure
typedef struct {
    int id;
    baggage_t* baggage;
    int bag_count;
    bool available;
} conveyor_t;

// Loader structure
typedef struct {
    int id;
    conveyor_t* conveyor;
} loader_t;

// Unloader structure
typedef struct {
    int id;
    conveyor_t* conveyor;
} unloader_t;

// Baggage loading thread
void* load_baggage(void* arg) {
    loader_t* loader = (loader_t*) arg;
    int conveyor_id = loader->conveyor->id;

    while (true) {
        // Wait for a bag to become available
        sem_wait(&baggage_sem);

        // Get a new bag
        baggage_t* bag = (baggage_t*) malloc(sizeof(baggage_t));
        bag->id = rand() % NUM_BAGS;
        bag->destination = rand() % NUM_CONVEYORS;

        // Wait for the conveyor belt to become available
        sem_wait(&conveyor_lock[conveyor_id]);

        // Place the bag on the conveyor belt
        loader->conveyor->baggage = bag;
        loader->conveyor->bag_count++;
        loader->conveyor->available = true;

        // Signal that the bag has been loaded
        sem_post(&loader_sem[loader->id]);

        // Release the lock on the conveyor belt
        sem_post(&conveyor_lock[conveyor_id]);
    }

    return NULL;
}

// Baggage unloading thread
void* unload_baggage(void* arg) {
    unloader_t* unloader = (unloader_t*) arg;
    int conveyor_id = unloader->conveyor->id;

    while (true) {
        // Wait for a conveyor belt to become available
        sem_wait(&conveyor_lock[conveyor_id]);

        // Wait for a bag to become available on the conveyor belt
        sem_wait(&conveyor_bag_count[conveyor_id]);

        // Unload the bag from the conveyor belt
        baggage_t* bag = unloader->conveyor->baggage;
        printf("Unloaded bag %d from conveyor belt %d\n", bag->id, conveyor_id);
        free(bag);

        // Decrement the bag count on the conveyor belt
        unloader->conveyor->bag_count--;

        // Signal that the bag has been unloaded
        sem_post(&unloader_sem[unloader->id]);

        // Release the lock on the conveyor belt
        sem_post(&conveyor_lock[conveyor_id]);
    }

    return NULL;
}

int main() {
    // Initialize the semaphores
    sem_init(&baggage_sem, 0, NUM_BAGS);
    for (int i = 0; i < NUM_LOADERS; i++) {
        sem_init(&loader_sem[i], 0, 0);
    }
    for (int i = 0; i < NUM_UNLOADERS; i++) {
        sem_init(&unloader_sem[i], 0, 0);
    }
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        sem_init(&conveyor_lock[i], 0, 1);
        sem_init(&conveyor_bag_count[i], 0, 0);
    }

    // Create the conveyor belts
    conveyor_t conveyors[NUM_CONVEYORS];
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        conveyors[i].id = i;
        conveyors[i].baggage = NULL;
        conveyors[i].bag_count = 0;
        conveyors[i].available = false;
    }

    // Create the loaders
    loader_t loaders[NUM_LOADERS];
    for (int i = 0; i < NUM_LOADERS; i++) {
        loaders[i].id = i;
        loaders[i].conveyor = &conveyors[rand() % NUM_CONVEYORS];
    }

    // Create the unloaders
    unloader_t unloaders[NUM_UNLOADERS];
    for (int i = 0; i < NUM_UNLOADERS; i++) {
        unloaders[i].id = i;
        unloaders[i].conveyor = &conveyors[rand() % NUM_CONVEYORS];
    }

    // Create the threads for the loaders and unloaders
    pthread_t loader_threads[NUM_LOADERS];
    pthread_t unloader_threads[NUM_UNLOADERS];

    for (int i = 0; i < NUM_LOADERS; i++) {
        pthread_create(&loader_threads[i], NULL, load_baggage, (void*) &loaders[i]);
    }

    for (int i = 0; i < NUM_UNLOADERS; i++) {
        pthread_create(&unloader_threads[i], NULL, unload_baggage, (void*) &unloaders[i]);
    }

    // Join the threads
    for (int i = 0; i < NUM_LOADERS; i++) {
        pthread_join(loader_threads[i], NULL);
    }

    for (int i = 0; i < NUM_UNLOADERS; i++) {
        pthread_join(unloader_threads[i], NULL);
    }

    // Destroy the semaphores
    sem_destroy(&baggage_sem);
    for (int i = 0; i < NUM_LOADERS; i++) {
        sem_destroy(&loader_sem[i]);
    }
    for (int i = 0; i < NUM_UNLOADERS; i++) {
        sem_destroy(&unloader_sem[i]);
    }
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        sem_destroy(&conveyor_lock[i]);
        sem_destroy(&conveyor_bag_count[i]);
    }

    return 0;
}