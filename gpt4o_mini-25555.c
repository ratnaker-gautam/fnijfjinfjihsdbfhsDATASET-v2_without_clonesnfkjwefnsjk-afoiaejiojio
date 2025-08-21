//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define HIGHWAY_LENGTH 50
#define NUM_CARS 5

sem_t road; // Semaphore for the highway

typedef struct {
    int id;
    int position;
    int direction; // 1 for right, -1 for left
} Car;

void* drive(void* arg) {
    Car* car = (Car*)arg;
    
    while (1) {
        // Move the car
        sem_wait(&road); // Enter the road

        // Update position
        car->position += car->direction;

        // Check boundaries
        if (car->position >= HIGHWAY_LENGTH) {
            car->position = HIGHWAY_LENGTH - 1;
            car->direction = -1; // Change direction to left
        }
        if (car->position < 0) {
            car->position = 0;
            car->direction = 1; // Change direction to right
        }
        
        printf("Car %d is at position %d\n", car->id, car->position);
        
        // Release the road
        sem_post(&road);
        
        // Sleep for a random time to simulate driving speed
        usleep(rand() % 200000); // up to 200 ms
    }
    
    return NULL;
}

int main() {
    srand(time(NULL));
    
    pthread_t cars[NUM_CARS];
    Car carData[NUM_CARS];

    sem_init(&road, 0, 1); // Initialize semaphore

    // Create car threads
    for (int i = 0; i < NUM_CARS; i++) {
        carData[i].id = i + 1;
        carData[i].position = rand() % HIGHWAY_LENGTH; // Random initial position
        carData[i].direction = (rand() % 2 == 0) ? 1 : -1; // Random direction
        
        pthread_create(&cars[i], NULL, drive, &carData[i]);
    }

    // Let the simulation run for 10 seconds
    sleep(10);

    // Cleanup
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_cancel(cars[i]); // Stop car threads
    }

    sem_destroy(&road); // Destroy semaphore

    printf("Traffic simulation ended.\n");
    return 0;
}