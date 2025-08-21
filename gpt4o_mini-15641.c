//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

#define ROAD_LENGTH 100
#define NUM_CARS 10
#define MAX_SPEED 3

typedef struct {
    int id;
    int position;
    int speed;
    int is_moving;
} Car;

Car cars[NUM_CARS];
pthread_mutex_t mutex;

void* car_behavior(void* arg) {
    Car* car = (Car*)arg;
    while (1) {
        pthread_mutex_lock(&mutex);
        
        // Randomly decide to speed up or slow down
        if (car->is_moving) {
            car->speed = (rand() % (MAX_SPEED + 1));
        } else {
            car->speed = 0;
        }
        car->position += car->speed;
        
        // Check if car is out of bounds
        if (car->position >= ROAD_LENGTH) {
            car->position = 0; // Reset position if it exceeds road length
        }
        
        printf("Car %d: Position %d, Speed %d\n", car->id, car->position, car->speed);
        
        pthread_mutex_unlock(&mutex);
        sleep(1); // Simulate time passing
    }
    return NULL;
}

void initialize_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].position = rand() % ROAD_LENGTH; // Random starting position
        cars[i].speed = 0; // Initial speed
        cars[i].is_moving = 1; // Cars are initially moving
    }
}

int main() {
    srand(time(NULL));
    pthread_t car_threads[NUM_CARS];

    pthread_mutex_init(&mutex, NULL);
    
    initialize_cars();
    
    // Create car threads
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_create(&car_threads[i], NULL, car_behavior, (void*)&cars[i]);
    }
    
    // Main loop to monitor traffic flow
    while (1) {
        pthread_mutex_lock(&mutex);
        
        // Logic to randomly stop cars to simulate traffic
        for (int i = 0; i < NUM_CARS; i++) {
            if (rand() % 5 == 0) { // 1 in 5 chance to stop
                cars[i].is_moving = 0;
            } else {
                cars[i].is_moving = 1;
            }
        }
        
        pthread_mutex_unlock(&mutex);
        sleep(2); // Sleep to observe behavior more clearly
    }
    
    // Cleanup and exit
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_cancel(car_threads[i]);
        pthread_join(car_threads[i], NULL);
    }
    
    pthread_mutex_destroy(&mutex);
    
    return 0;
}