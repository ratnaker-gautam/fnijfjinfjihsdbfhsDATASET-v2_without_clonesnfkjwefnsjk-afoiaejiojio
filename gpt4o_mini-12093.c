//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_CARS 10
#define ROAD_LENGTH 50
#define NUM_LOOPS 5

typedef struct {
    int id;               // Car ID
    int position;         // Car position on road
    int speed;            // Car speed
} Car;

Car cars[NUM_CARS];
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* simulate_car(void* arg) {
    Car* car = (Car*) arg;
    int loop = 0;
    
    while (loop < NUM_LOOPS) {
        pthread_mutex_lock(&mutex);
        
        // Update car position
        car->position += car->speed;
        
        // Wrap around if out of bounds
        if (car->position >= ROAD_LENGTH) {
            car->position -= ROAD_LENGTH;
            printf("Car %d has wrapped around to the start.\n", car->id);
        }
        
        // Print current position of the car
        printf("Car %d is at position %d\n", car->id, car->position);
        
        pthread_mutex_unlock(&mutex);
        
        // Sleep to simulate time taken to move
        usleep(100000); // Sleep for 100 milliseconds
        loop++;
    }
    
    return NULL;
}

void initialize_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].position = 0; // Start at position 0
        cars[i].speed = rand() % 3 + 1; // Speed between 1 and 3
    }
}

int main() {
    srand(time(NULL));
    pthread_t threads[NUM_CARS];
    
    initialize_cars();
    
    // Create threads for each car
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_create(&threads[i], NULL, simulate_car, (void*)&cars[i]);
    }
    
    // Wait for all threads to finish
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    printf("Traffic simulation completed.\n");
    return 0;
}