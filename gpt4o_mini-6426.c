//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LANE_LENGTH 20
#define MAX_CARS 10
#define SIMULATION_TIME 20

typedef struct {
    int position;
    int speed;
} Car;

void initializeCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        cars[i].position = rand() % LANE_LENGTH; // Random initial position
        cars[i].speed = rand() % 3 + 1; // Random speed between 1 and 3
    }
}

void printLane(Car cars[], int numCars) {
    char lane[LANE_LENGTH + 1] = {0}; // +1 for null terminator
    for (int i = 0; i < LANE_LENGTH; i++) {
        lane[i] = '.';
    }
    for (int i = 0; i < numCars; i++) {
        if (cars[i].position < LANE_LENGTH)
            lane[cars[i].position] = 'C';
    }
    lane[LANE_LENGTH] = '\0'; // null terminate
    printf("%s\n", lane);
}

void updateCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        if (cars[i].position + cars[i].speed < LANE_LENGTH) {
            cars[i].position += cars[i].speed;
        } else {
            // Reached the end of the lane
            cars[i].position = LANE_LENGTH; // Car leaves the lane
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generator

    int numCars = rand() % (MAX_CARS + 1); // Random number of cars
    Car cars[MAX_CARS];

    initializeCars(cars, numCars);

    printf("Traffic Flow Simulation\n");
    printf("-------------------------\n");

    for (int time = 0; time < SIMULATION_TIME; time++) {
        printf("Time: %d\n", time);
        printLane(cars, numCars);
        updateCars(cars, numCars);
        printf("-------------------------\n");
        // Adding a delay for better visualization
        for (volatile long int i = 0; i < 50000000; i++);
    }

    return 0;
}