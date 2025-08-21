//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define ROAD_LENGTH 100
#define NUM_CARS 10
#define SIMULATION_TIME 30

typedef struct {
    int id;
    int position;
    int speed;
} Car;

Car cars[NUM_CARS];
pthread_mutex_t road_lock;

void* drive(void* arg) {
    Car* car = (Car*)arg;
    while (1) {
        pthread_mutex_lock(&road_lock);
        car->position += car->speed;
        if (car->position >= ROAD_LENGTH) {
            car->position = ROAD_LENGTH;
        }
        printf("Car %d is at position %d\n", car->id, car->position);
        pthread_mutex_unlock(&road_lock);
        
        if (car->position >= ROAD_LENGTH) {
            break; // Car reached the end of the road
        }

        // Simulate variable speed
        car->speed = rand() % 3 + 1; // Random speed between 1 and 3
        usleep(500000); // Sleep for 0.5 second
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t car_threads[NUM_CARS];
    pthread_mutex_init(&road_lock, NULL);
    
    // Initialize cars
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0;
        cars[i].speed = rand() % 3 + 1; // Random speed between 1 and 3
        pthread_create(&car_threads[i], NULL, drive, (void*)&cars[i]);
    }

    sleep(SIMULATION_TIME); // Run simulation for a defined period

    // Ending the simulation and joining threads
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_cancel(car_threads[i]);
        pthread_join(car_threads[i], NULL);
    }

    pthread_mutex_destroy(&road_lock);
    printf("Traffic simulation ended.\n");
    return 0;
}