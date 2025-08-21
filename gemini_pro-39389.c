//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <unistd.h>

#define NUM_BAGS 100
#define NUM_CONVEYORS 5
#define NUM_LOADERS 3
#define NUM_UNLOADERS 2

typedef struct bag {
    int id;
    int destination;
} bag_t;

typedef struct conveyor {
    int id;
    bool empty;
    bag_t *bag;
} conveyor_t;

typedef struct loader {
    int id;
    conveyor_t *conveyor;
} loader_t;

typedef struct unloader {
    int id;
    conveyor_t *conveyor;
} unloader_t;

conveyor_t conveyors[NUM_CONVEYORS];
loader_t loaders[NUM_LOADERS];
unloader_t unloaders[NUM_UNLOADERS];
bag_t bags[NUM_BAGS];

pthread_mutex_t conveyors_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t conveyors_cond = PTHREAD_COND_INITIALIZER;

void *loader_thread(void *arg) {
    loader_t *loader = (loader_t *)arg;

    while (true) {
        pthread_mutex_lock(&conveyors_mutex);
        while (loader->conveyor->empty) {
            pthread_cond_wait(&conveyors_cond, &conveyors_mutex);
        }

        bag_t *bag = loader->conveyor->bag;
        loader->conveyor->empty = true;
        pthread_cond_signal(&conveyors_cond);
        pthread_mutex_unlock(&conveyors_mutex);

        printf("Loader %d loaded bag %d onto conveyor %d\n", loader->id, bag->id, loader->conveyor->id);
    }

    return NULL;
}

void *unloader_thread(void *arg) {
    unloader_t *unloader = (unloader_t *)arg;

    while (true) {
        pthread_mutex_lock(&conveyors_mutex);
        while (!unloader->conveyor->empty) {
            pthread_cond_wait(&conveyors_cond, &conveyors_mutex);
        }

        bag_t *bag = unloader->conveyor->bag;
        unloader->conveyor->empty = false;
        pthread_cond_signal(&conveyors_cond);
        pthread_mutex_unlock(&conveyors_mutex);

        printf("Unloader %d unloaded bag %d from conveyor %d\n", unloader->id, bag->id, unloader->conveyor->id);
    }

    return NULL;
}

int main() {
    // Initialize conveyors
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        conveyors[i].id = i;
        conveyors[i].empty = true;
        conveyors[i].bag = NULL;
    }

    // Initialize loaders
    for (int i = 0; i < NUM_LOADERS; i++) {
        loaders[i].id = i;
        loaders[i].conveyor = &conveyors[i % NUM_CONVEYORS];
    }

    // Initialize unloaders
    for (int i = 0; i < NUM_UNLOADERS; i++) {
        unloaders[i].id = i;
        unloaders[i].conveyor = &conveyors[(i + 1) % NUM_CONVEYORS];
    }

    // Initialize bags
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i;
        bags[i].destination = rand() % NUM_CONVEYORS;
    }

    // Create loader threads
    pthread_t loader_threads[NUM_LOADERS];
    for (int i = 0; i < NUM_LOADERS; i++) {
        pthread_create(&loader_threads[i], NULL, loader_thread, &loaders[i]);
    }

    // Create unloader threads
    pthread_t unloader_threads[NUM_UNLOADERS];
    for (int i = 0; i < NUM_UNLOADERS; i++) {
        pthread_create(&unloader_threads[i], NULL, unloader_thread, &unloaders[i]);
    }

    // Load bags onto conveyors
    for (int i = 0; i < NUM_BAGS; i++) {
        pthread_mutex_lock(&conveyors_mutex);
        while (!conveyors[bags[i].destination].empty) {
            pthread_cond_wait(&conveyors_cond, &conveyors_mutex);
        }

        conveyors[bags[i].destination].bag = &bags[i];
        conveyors[bags[i].destination].empty = false;
        pthread_cond_signal(&conveyors_cond);
        pthread_mutex_unlock(&conveyors_mutex);

        usleep(100000); // Simulate loading time
    }

    // Wait for loader and unloader threads to finish
    for (int i = 0; i < NUM_LOADERS; i++) {
        pthread_join(loader_threads[i], NULL);
    }

    for (int i = 0; i < NUM_UNLOADERS; i++) {
        pthread_join(unloader_threads[i], NULL);
    }

    return 0;
}