//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_CARS 5
#define ROAD_LENGTH 20
#define SLEEP_TIME 1

typedef struct {
    int id;
    int position;
} Car;

Car cars[NUM_CARS];
sem_t road;

void *car_behavior(void *arg) {
    Car *car = (Car *)arg;
    while (car->position < ROAD_LENGTH) {
        // Try to enter the road
        sem_wait(&road);
        
        // Move forward
        car->position++;
        printf("Car %d is at position %d\n", car->id, car->position);
        
        // Simulate the time it takes for the car to move to the next position
        sleep(SLEEP_TIME);
        
        // Temporarily pass the chance to other cars
        sem_post(&road);
    }
    
    printf("Car %d has exited the road\n", car->id);
    return NULL;
}

int main() {
    pthread_t threads[NUM_CARS];
    sem_init(&road, 0, 1); // Initialize semaphore with 1 resource

    // Create cars and their respective threads
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1; // Car IDs start from 1
        cars[i].position = 0;
        pthread_create(&threads[i], NULL, car_behavior, (void *)&cars[i]);
    }

    // Wait for all cars to finish
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&road); // Clean up semaphore
    printf("All cars have exited the simulation.\n");
    return 0;
}