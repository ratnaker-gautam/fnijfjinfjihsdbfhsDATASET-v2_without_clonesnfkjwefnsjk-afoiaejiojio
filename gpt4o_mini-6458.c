//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#define ROAD_LENGTH 100
#define NUM_CARS 5
#define SIMULATION_TIME 30 // in seconds

typedef struct {
    int id;
    int position;
    int speed; // in units per second
    int has_crashed; // 0: no crash, 1: crashed
} Car;

Car cars[NUM_CARS];
pthread_mutex_t road_mutex;

void *move_car(void *carptr) {
    Car *car = (Car *)carptr;

    while (!car->has_crashed) {
        sleep(1);
        // Move car
        pthread_mutex_lock(&road_mutex);
        if (car->position + car->speed < ROAD_LENGTH) {
            car->position += car->speed;
        } else {
            car->position = ROAD_LENGTH; // reached the end
        }
        printf("Car %d is now at position %d.\n", car->id, car->position);
        pthread_mutex_unlock(&road_mutex);

        // Check for crashes
        for (int i = 0; i < NUM_CARS; i++) {
            if (i != car->id && cars[i].position == car->position) {
                printf("Car %d has crashed with Car %d at position %d!\n", car->id, cars[i].id, car->position);
                car->has_crashed = 1;
                cars[i].has_crashed = 1;
                break;
            }
        }
    }
    return NULL;
}

void initialize_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].position = 0; // all cars start at position 0
        cars[i].speed = rand() % 3 + 1; // each car has a random speed between 1 and 3
        cars[i].has_crashed = 0;
    }
}

int main() {
    srand(time(NULL));
    initialize_cars();

    pthread_mutex_init(&road_mutex, NULL);
    pthread_t threads[NUM_CARS];

    for (int i = 0; i < NUM_CARS; i++) {
        pthread_create(&threads[i], NULL, move_car, (void *)&cars[i]);
    }

    sleep(SIMULATION_TIME);

    // Terminating all cars
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].has_crashed = 1; // signal cars to stop moving
    }

    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&road_mutex);

    printf("Simulation ended.\n");
    return 0;
}