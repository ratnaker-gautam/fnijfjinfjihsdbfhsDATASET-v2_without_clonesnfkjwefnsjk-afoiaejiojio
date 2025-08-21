//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include <time.h>

#define MAX_CARS 10
#define ROAD_LENGTH 20
#define SIMULATION_STEPS 100
#define CAR_MOVEMENT_DELAY 100000 // In microseconds

typedef struct {
    int id;
    int position;
    pthread_t thread;
} Car;

Car cars[MAX_CARS];
int road[ROAD_LENGTH] = { 0 };
pthread_mutex_t road_lock;

void* car_behavior(void* arg) {
    Car* car = (Car*)arg;

    for (int step = 0; step < SIMULATION_STEPS; ++step) {
        usleep(CAR_MOVEMENT_DELAY);

        pthread_mutex_lock(&road_lock);

        if (car->position < ROAD_LENGTH - 1 && road[car->position + 1] == 0) {
            road[car->position] = 0; // Leave the position
            car->position++;
            road[car->position] = car->id; // Move to new position
            printf("Car %d moved to position %d\n", car->id, car->position);
        } else {
            printf("Car %d could not move from position %d\n", car->id, car->position);
        }

        pthread_mutex_unlock(&road_lock);
    }

    return NULL;
}

void setup_road() {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = 0; // Initialize the road as empty
    }
}

void setup_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0; // Start at the beginning of the road
        road[cars[i].position] = cars[i].id; // Place the car on the road
    }
}

void print_road() {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        if (road[i] == 0) {
            printf("[ ]"); // Empty space
        } else {
            printf("[%d]", road[i]); // Car ID
        }
    }
    printf("\n");
}

int main() {
    // Setup the road and cars
    setup_road();
    setup_cars();

    pthread_mutex_init(&road_lock, NULL);

    // Create car threads
    for (int i = 0; i < MAX_CARS; i++) {
        pthread_create(&cars[i].thread, NULL, car_behavior, (void*)&cars[i]);
    }

    // Main loop to print road status
    for (int step = 0; step < SIMULATION_STEPS; ++step) {
        usleep(500000); // Print every half second
        print_road();
    }

    // Wait for all car threads to finish
    for (int i = 0; i < MAX_CARS; i++) {
        pthread_join(cars[i].thread, NULL);
    }

    // Clean up and finish
    pthread_mutex_destroy(&road_lock);
    return 0;
}