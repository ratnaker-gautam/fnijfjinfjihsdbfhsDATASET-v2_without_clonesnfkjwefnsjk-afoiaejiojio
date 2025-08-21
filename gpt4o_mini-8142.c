//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define ROAD_LENGTH 50
#define NUM_CARS 5
#define MAX_SPEED 3
#define MIN_SPEED 1

typedef struct {
    int id;
    int position;
    int speed;
} Car;

Car cars[NUM_CARS];
sem_t roadSemaphore;

void* drive(void* arg) {
    Car* car = (Car*)arg;
    
    while (1) {
        // Randomly change speed
        car->speed = rand() % MAX_SPEED + MIN_SPEED;

        // Acquire semaphore
        sem_wait(&roadSemaphore);
        
        // Move car
        car->position += car->speed;

        // Check if the position is within road length
        if (car->position >= ROAD_LENGTH) {
            car->position = 0; // Loop around if it goes out of bounds
        }

        // Print the current status
        printf("Car %d is at position %d with speed %d\n", car->id, car->position, car->speed);

        // Release semaphore
        sem_post(&roadSemaphore);
        
        sleep(1); // Simulate time taken to drive
    }

    return NULL;
}

void initializeCars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0;
        cars[i].speed = 0;
    }
}

int main() {
    srand(time(NULL));
    sem_init(&roadSemaphore, 0, 1); // Initialize semaphore

    pthread_t carThreads[NUM_CARS];
    initializeCars();

    // Create car threads
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_create(&carThreads[i], NULL, drive, &cars[i]);
    }

    // Run for a specific duration or allow interruption
    printf("Traffic flow simulation running. Press Ctrl+C to stop.\n");
    
    // Wait for threads to finish (they won't in this example)
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(carThreads[i], NULL);
    }

    // Cleanup
    sem_destroy(&roadSemaphore);
    return 0;
}