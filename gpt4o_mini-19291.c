//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define NUM_CARS 5
#define ROAD_LENGTH 20
#define MAX_SPEED 2

typedef struct {
    int id;
    int position;
    int speed;
    int distance;
    pthread_mutex_t *road_mutex;
} Car;

void *drive(void *arg) {
    Car *car = (Car *)arg;
    while (car->position < ROAD_LENGTH) {
        pthread_mutex_lock(car->road_mutex);
        
        car->speed = rand() % MAX_SPEED + 1; // Set random speed
        car->distance += car->speed;
        car->position += car->speed;

        // Ensure the car doesn't exceed the road length
        if (car->position >= ROAD_LENGTH) {
            car->position = ROAD_LENGTH;
        }

        printf("Car %d is at position %d with speed %d\n", car->id, car->position, car->speed);

        pthread_mutex_unlock(car->road_mutex);
        sleep(1); // Simulate time passing
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t cars[NUM_CARS];
    Car car_data[NUM_CARS];
    pthread_mutex_t road_mutex;

    // Initialize road mutex
    pthread_mutex_init(&road_mutex, NULL);

    // Create and start car threads
    for (int i = 0; i < NUM_CARS; i++) {
        car_data[i].id = i + 1;
        car_data[i].position = 0;
        car_data[i].speed = 0;
        car_data[i].distance = 0;
        car_data[i].road_mutex = &road_mutex;

        if (pthread_create(&cars[i], NULL, drive, (void *)&car_data[i]) != 0) {
            fprintf(stderr, "Error creating thread for Car %d\n", i + 1);
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(cars[i], NULL);
    }

    // Clean up mutex
    pthread_mutex_destroy(&road_mutex);
    printf("All cars have reached the end of the road!\n");

    return 0;
}