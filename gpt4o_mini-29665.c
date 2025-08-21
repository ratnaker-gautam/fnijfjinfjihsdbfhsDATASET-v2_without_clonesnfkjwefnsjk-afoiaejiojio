//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>
#include <time.h>

#define CONVEYOR_BELT_SIZE 10
#define NUM_LOADERS 3
#define NUM_UNLOADERS 2

sem_t empty, full;
pthread_mutex_t mutex;
int conveyor_belt[CONVEYOR_BELT_SIZE];
int in = 0, out = 0;

void* loader(void* arg) {
    int id = *((int*)arg);
    while (1) {
        sleep(rand() % 3 + 1); // Simulate time to load a bag
        int bag = rand() % 1000; // Create a unique baggage number
        sem_wait(&empty);
        pthread_mutex_lock(&mutex);

        conveyor_belt[in] = bag;
        printf("Loader %d loaded baggage %d\n", id, bag);
        in = (in + 1) % CONVEYOR_BELT_SIZE;

        pthread_mutex_unlock(&mutex);
        sem_post(&full);
    }
    return NULL;
}

void* unloader(void* arg) {
    int id = *((int*)arg);
    while (1) {
        sem_wait(&full);
        pthread_mutex_lock(&mutex);

        int bag = conveyor_belt[out];
        printf("Unloader %d unloaded baggage %d\n", id, bag);
        out = (out + 1) % CONVEYOR_BELT_SIZE;

        pthread_mutex_unlock(&mutex);
        sem_post(&empty);
        sleep(rand() % 4 + 1); // Simulate time to handle a bag
    }
    return NULL;
}

int main() {
    pthread_t loaders[NUM_LOADERS], unloaders[NUM_UNLOADERS];
    int loader_ids[NUM_LOADERS], unloader_ids[NUM_UNLOADERS];

    // Initialization
    sem_init(&empty, 0, CONVEYOR_BELT_SIZE);
    sem_init(&full, 0, 0);
    pthread_mutex_init(&mutex, NULL);
    srand(time(NULL));

    // Create loader threads
    for (int i = 0; i < NUM_LOADERS; i++) {
        loader_ids[i] = i + 1;
        pthread_create(&loaders[i], NULL, loader, &loader_ids[i]);
    }

    // Create unloader threads
    for (int i = 0; i < NUM_UNLOADERS; i++) {
        unloader_ids[i] = i + 1;
        pthread_create(&unloaders[i], NULL, unloader, &unloader_ids[i]);
    }

    // Join loader threads
    for (int i = 0; i < NUM_LOADERS; i++) {
        pthread_join(loaders[i], NULL);
    }

    // Join unloader threads
    for (int i = 0; i < NUM_UNLOADERS; i++) {
        pthread_join(unloaders[i], NULL);
    }

    // Cleanup
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    return 0;
}