//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define ROAD_LENGTH 50
#define NUM_CARS 10
#define EMPTY ' '
#define CAR 'C'

typedef struct {
    int position;
    int speed;
} Car;

void initializeCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = 1 + rand() % 3; // Speed between 1 and 3
    }
}

void printRoad(Car cars[], int numCars) {
    char road[ROAD_LENGTH + 1];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = EMPTY;
    }
    road[ROAD_LENGTH] = '\0';

    for (int i = 0; i < numCars; i++) {
        if (cars[i].position < ROAD_LENGTH) {
            road[cars[i].position] = CAR;
        }
    }

    printf("\r%s", road);
    fflush(stdout);
}

void updateCarPositions(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        cars[i].position += cars[i].speed;
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position = ROAD_LENGTH - 1; // Keep car in bounds
        }
    }
}

void simulateTrafficFlow() {
    Car cars[NUM_CARS];
    int simulationTime = 30; // seconds
    time_t startTime = time(NULL);

    initializeCars(cars, NUM_CARS);

    while (difftime(time(NULL), startTime) < simulationTime) {
        printRoad(cars, NUM_CARS);
        updateCarPositions(cars, NUM_CARS);
        sleep(1); // sleep for 1 second
    }

    printf("\nTraffic flow simulation ended.\n");
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    simulateTrafficFlow();
    return 0;
}