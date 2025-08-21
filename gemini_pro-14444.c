//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multi-threaded
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

#define BAGGAGE_NUM 100
#define CONVEYOR_BELT_SIZE 10
#define LOADING_BAY_SIZE 10

// Semaphores
sem_t baggage_count;
sem_t conveyor_belt_empty;
sem_t conveyor_belt_full;
sem_t loading_bay_empty;
sem_t loading_bay_full;

// Mutex
pthread_mutex_t mutex;

// Baggage
struct baggage {
    int id;
    int weight;
    int destination;
};

// Conveyor belt
struct conveyor_belt {
    struct baggage *baggage[CONVEYOR_BELT_SIZE];
    int head;
    int tail;
};

// Loading bay
struct loading_bay {
    struct baggage *baggage[LOADING_BAY_SIZE];
    int head;
    int tail;
};

// Initialize baggage
void initialize_baggage(struct baggage *baggage, int id, int weight, int destination) {
    baggage->id = id;
    baggage->weight = weight;
    baggage->destination = destination;
}

// Initialize conveyor belt
void initialize_conveyor_belt(struct conveyor_belt *conveyor_belt) {
    conveyor_belt->head = 0;
    conveyor_belt->tail = 0;
}

// Initialize loading bay
void initialize_loading_bay(struct loading_bay *loading_bay) {
    loading_bay->head = 0;
    loading_bay->tail = 0;
}

// Load baggage onto conveyor belt
void load_baggage(struct conveyor_belt *conveyor_belt, struct baggage *baggage) {
    sem_wait(&conveyor_belt_empty);
    pthread_mutex_lock(&mutex);
    conveyor_belt->baggage[conveyor_belt->tail] = baggage;
    conveyor_belt->tail = (conveyor_belt->tail + 1) % CONVEYOR_BELT_SIZE;
    pthread_mutex_unlock(&mutex);
    sem_post(&conveyor_belt_full);
}

// Unload baggage from conveyor belt
struct baggage *unload_baggage(struct conveyor_belt *conveyor_belt) {
    sem_wait(&conveyor_belt_full);
    pthread_mutex_lock(&mutex);
    struct baggage *baggage = conveyor_belt->baggage[conveyor_belt->head];
    conveyor_belt->head = (conveyor_belt->head + 1) % CONVEYOR_BELT_SIZE;
    pthread_mutex_unlock(&mutex);
    sem_post(&conveyor_belt_empty);
    return baggage;
}

// Load baggage onto loading bay
void load_loading_bay(struct loading_bay *loading_bay, struct baggage *baggage) {
    sem_wait(&loading_bay_empty);
    pthread_mutex_lock(&mutex);
    loading_bay->baggage[loading_bay->tail] = baggage;
    loading_bay->tail = (loading_bay->tail + 1) % LOADING_BAY_SIZE;
    pthread_mutex_unlock(&mutex);
    sem_post(&loading_bay_full);
}

// Unload baggage from loading bay
struct baggage *unload_loading_bay(struct loading_bay *loading_bay) {
    sem_wait(&loading_bay_full);
    pthread_mutex_lock(&mutex);
    struct baggage *baggage = loading_bay->baggage[loading_bay->head];
    loading_bay->head = (loading_bay->head + 1) % LOADING_BAY_SIZE;
    pthread_mutex_unlock(&mutex);
    sem_post(&loading_bay_empty);
    return baggage;
}

// Baggage handler thread
void *baggage_handler_thread(void *arg) {
    struct baggage *baggage;

    while (1) {
        // Load baggage onto conveyor belt
        load_baggage(arg, baggage);

        // Unload baggage from conveyor belt
        baggage = unload_baggage(arg);

        // Load baggage onto loading bay
        load_loading_bay(arg, baggage);
    }

    return NULL;
}

// Main function
int main() {
    // Initialize semaphores
    sem_init(&baggage_count, 0, BAGGAGE_NUM);
    sem_init(&conveyor_belt_empty, 0, CONVEYOR_BELT_SIZE);
    sem_init(&conveyor_belt_full, 0, 0);
    sem_init(&loading_bay_empty, 0, LOADING_BAY_SIZE);
    sem_init(&loading_bay_full, 0, 0);

    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);

    // Initialize baggage
    struct baggage baggage[BAGGAGE_NUM];
    for (int i = 0; i < BAGGAGE_NUM; i++) {
        initialize_baggage(&baggage[i], i, rand() % 100, rand() % 10);
    }

    // Initialize conveyor belt
    struct conveyor_belt conveyor_belt;
    initialize_conveyor_belt(&conveyor_belt);

    // Initialize loading bay
    struct loading_bay loading_bay;
    initialize_loading_bay(&loading_bay);

    // Create baggage handler threads
    pthread_t baggage_handler_threads[10];
    for (int i = 0; i < 10; i++) {
        pthread_create(&baggage_handler_threads[i], NULL, baggage_handler_thread, &conveyor_belt);
    }

    // Join baggage handler threads
    for (int i = 0; i < 10; i++) {
        pthread_join(baggage_handler_threads[i], NULL);
    }

    // Destroy semaphores
    sem_destroy(&baggage_count);
    sem_destroy(&conveyor_belt_empty);
    sem_destroy(&conveyor_belt_full);
    sem_destroy(&loading_bay_empty);
    sem_destroy(&loading_bay_full);

    // Destroy mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}