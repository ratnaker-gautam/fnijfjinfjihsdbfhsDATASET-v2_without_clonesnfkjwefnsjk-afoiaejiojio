//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: secure
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <limits.h>
#include <stdbool.h>

#define NUM_LANES 3
#define NUM_CARS 10
#define ROAD_LENGTH 1000

typedef struct car {
    int id;
    int lane;
    int position;
    int speed;
} car_t;

typedef struct lane {
    car_t* cars[NUM_CARS];
} lane_t;

typedef struct road {
    lane_t lanes[NUM_LANES];
} road_t;

road_t road;
pthread_mutex_t road_mutex;

void init_road() {
    for (int i = 0; i < NUM_LANES; i++) {
        for (int j = 0; j < NUM_CARS; j++) {
            road.lanes[i].cars[j] = NULL;
        }
    }
}

void* car_thread(void* arg) {
    car_t* car = (car_t*)arg;

    // Initialize car
    car->id = rand() % INT_MAX;
    car->lane = rand() % NUM_LANES;
    car->position = 0;
    car->speed = rand() % 100;

    while (true) {
        // Acquire road mutex
        pthread_mutex_lock(&road_mutex);

        // Move car
        car->position += car->speed;

        // Check if car has reached end of road
        if (car->position >= ROAD_LENGTH) {
            // Remove car from road
            road.lanes[car->lane].cars[car->id] = NULL;

            // Release road mutex
            pthread_mutex_unlock(&road_mutex);

            // Exit thread
            pthread_exit(NULL);
        }

        // Check if car is in front of another car
        car_t* front_car = road.lanes[car->lane].cars[(car->id + 1) % NUM_CARS];
        if (front_car != NULL && car->position >= front_car->position) {
            // Slow down car
            car->speed = front_car->speed - 1;
        }

        // Release road mutex
        pthread_mutex_unlock(&road_mutex);

        // Sleep for a bit
        usleep(100000);
    }

    return NULL;
}

int main() {
    // Initialize road
    init_road();

    // Initialize random number generator
    srand(time(NULL));

    // Create car threads
    pthread_t car_threads[NUM_CARS];
    for (int i = 0; i < NUM_CARS; i++) {
        car_t* car = malloc(sizeof(car_t));
        pthread_create(&car_threads[i], NULL, car_thread, (void*)car);
    }

    // Join car threads
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(car_threads[i], NULL);
    }

    return 0;
}