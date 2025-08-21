//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_ROADS 4
#define NUM_CARS 10
#define NUM_SEMAPHORES 4
#define RED_LIGHT 0
#define GREEN_LIGHT 1

// Semaphore for each road
sem_t semaphores[NUM_SEMAPHORES];

// Initialize semaphores
void init_semaphores() {
    int i;
    for (i = 0; i < NUM_SEMAPHORES; i++) {
        sem_init(&semaphores[i], 0, GREEN_LIGHT);
    }
}

// Function to simulate a car driving through an intersection
void *car(void *arg) {
    int road = *(int *) arg;
    int car_num = rand() % NUM_CARS;

    printf("Car %d is driving on road %d\n", car_num, road);

    // Wait for green light
    sem_wait(&semaphores[road]);

    // Drive through intersection
    sleep(1);

    // Signal next car can go
    sem_post(&semaphores[road]);

    pthread_exit(0);
}

// Main function to start simulation
int main() {
    pthread_t threads[NUM_CARS];
    int i, j;

    // Initialize semaphores
    init_semaphores();

    // Create cars
    for (i = 0; i < NUM_CARS; i++) {
        for (j = 0; j < NUM_ROADS; j++) {
            pthread_create(&threads[i], NULL, car, &j);
        }
    }

    // Wait for all cars to finish
    for (i = 0; i < NUM_CARS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}