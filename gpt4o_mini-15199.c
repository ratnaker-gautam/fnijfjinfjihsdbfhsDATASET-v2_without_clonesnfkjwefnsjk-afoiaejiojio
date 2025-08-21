//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <stdbool.h>
#include <time.h>

#define NUM_CARS 10
#define ROAD_LENGTH 50
#define MAX_SPEED 3

typedef struct {
    int id;
    int position;
    int speed;
    pthread_mutex_t *mutex;
} Car;

void *move_car(void *arg) {
    Car *car = (Car *)arg;
    srand(time(NULL) ^ (car->id << 16)); // Random seed based on car ID
    while (car->position < ROAD_LENGTH) {
        pthread_mutex_lock(car->mutex);
        
        // Update speed randomly
        car->speed = rand() % MAX_SPEED + 1;
        
        // Move the car
        car->position += car->speed;
        if (car->position > ROAD_LENGTH) {
            car->position = ROAD_LENGTH; // Don't exceed road length
        }
        
        // Display car position
        printf("Car %d is at position %d (speed: %d)\n", car->id, car->position, car->speed);
        
        pthread_mutex_unlock(car->mutex);
        sleep(1); // Sleep for a second before next move
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_CARS];
    Car cars[NUM_CARS];
    pthread_mutex_t mutex;

    // Initialize the mutex
    if (pthread_mutex_init(&mutex, NULL) != 0) {
        fprintf(stderr, "Failed to initialize mutex\n");
        return 1;
    }

    // Create cars and initialize their properties
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].position = 0;
        cars[i].speed = 0;
        cars[i].mutex = &mutex;
        pthread_create(&threads[i], NULL, move_car, &cars[i]);
    }

    // Wait for all cars to finish
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);
    
    printf("All cars have reached the end of the road!\n");
    return 0;
}