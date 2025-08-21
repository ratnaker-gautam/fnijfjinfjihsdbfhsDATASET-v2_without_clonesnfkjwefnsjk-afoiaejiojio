//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define ROAD_LENGTH 100
#define NUM_CARS 10
#define MAX_SPEED 3
#define SIMULATION_STEPS 50

typedef struct Car {
    int position;
    int speed;
} Car;

void initializeCars(Car cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = (rand() % MAX_SPEED) + 1; // Random speed between 1 and MAX_SPEED
    }
}

void printRoad(Car cars[], int num_cars) {
    char road[ROAD_LENGTH + 1];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = '.';
    }
    road[ROAD_LENGTH] = '\0'; // Null-terminate the string

    for (int i = 0; i < num_cars; i++) {
        if (cars[i].position < ROAD_LENGTH) {
            road[cars[i].position] = 'C'; // Represent car with 'C'
        }
    }
    printf("%s\n", road);
}

void moveCars(Car cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        // Move the car forward based on its speed
        cars[i].position += cars[i].speed;

        // Ensure the car wraps around the road
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position = cars[i].position % ROAD_LENGTH;
        }
    }
}

void adjustSpeeds(Car cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        // Check for interactions with other cars
        for (int j = 0; j < num_cars; j++) {
            if (i != j && cars[i].position == cars[j].position) {
                // Collision detected, slow down the car
                if (cars[i].speed > 1) {
                    cars[i].speed--;
                }
                if (cars[j].speed > 1) {
                    cars[j].speed--;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    Car cars[NUM_CARS];
    initializeCars(cars, NUM_CARS);

    for (int step = 0; step < SIMULATION_STEPS; step++) {
        printf("Step %d:\n", step + 1);
        printRoad(cars, NUM_CARS);
        
        adjustSpeeds(cars, NUM_CARS);
        moveCars(cars, NUM_CARS);

        usleep(500000); // Sleep for 0.5 seconds to simulate time passing
    }

    return 0;
}