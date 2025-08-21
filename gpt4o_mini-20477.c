//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_VEHICLES 10

typedef struct {
    int id;
    int direction; // 0 = North, 1 = East, 2 = South, 3 = West
} Vehicle;

sem_t intersection;
pthread_mutex_t mutex;
Vehicle vehicles[NUM_VEHICLES];

void* vehicle_action(void* arg) {
    Vehicle* v = (Vehicle*)arg;
    
    printf("Vehicle %d arriving from direction %d.\n", v->id, v->direction);
    
    // Attempting to enter the intersection
    sem_wait(&intersection);
    
    // Simulate crossing the intersection
    printf("Vehicle %d is crossing the intersection.\n", v->id);
    sleep(1); // Simulate the time taken to cross
    
    // Leaving the intersection
    printf("Vehicle %d has crossed the intersection.\n", v->id);
    sem_post(&intersection);
    
    free(v);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_VEHICLES];
    int err;

    // Initializing semaphore to 1 to allow one vehicle at a time
    sem_init(&intersection, 0, 1);
    
    // Create vehicle threads
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].id = i + 1;
        vehicles[i].direction = rand() % 4; // Random direction
        
        Vehicle* v = malloc(sizeof(Vehicle));
        if (v == NULL) {
            fprintf(stderr, "Memory allocation failed.\n");
            return 1;
        }
        *v = vehicles[i]; // Copy the data
        
        err = pthread_create(&threads[i], NULL, vehicle_action, (void*)v);
        if (err != 0) {
            fprintf(stderr, "Error creating thread %d: %d\n", i, err);
            free(v);
        }
    }

    // Wait for all vehicle threads to finish
    for (int i = 0; i < NUM_VEHICLES; i++) {
        pthread_join(threads[i], NULL);
    }
    
    // Destroy semaphore
    sem_destroy(&intersection);
    return 0;
}