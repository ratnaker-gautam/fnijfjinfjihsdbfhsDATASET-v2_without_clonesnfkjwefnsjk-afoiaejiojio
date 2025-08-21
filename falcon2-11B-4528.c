//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define constants
#define MAX_ROADS 100
#define MAX_CARS 100

// Define data structures
struct Road {
    int start;
    int end;
    int capacity;
};

struct Car {
    int position;
    int roadIndex;
};

// Define functions
void initializeRoads(struct Road* roads, int numRoads) {
    for (int i = 0; i < numRoads; i++) {
        roads[i].start = rand() % MAX_ROADS;
        roads[i].end = rand() % MAX_ROADS;
        roads[i].capacity = rand() % MAX_ROADS;
    }
}

void initializeCars(struct Car* cars, int numCars) {
    for (int i = 0; i < numCars; i++) {
        cars[i].position = rand() % MAX_ROADS;
        cars[i].roadIndex = rand() % MAX_ROADS;
    }
}

void updateRoads(struct Road* roads, struct Car* cars, int numRoads) {
    for (int i = 0; i < numRoads; i++) {
        if (roads[i].capacity > 0) {
            struct Car* currentCar = &cars[i];
            struct Car* nextCar = &cars[(i + 1) % numRoads];
            if (nextCar->roadIndex == roads[i].end) {
                roads[i].capacity--;
                currentCar->roadIndex = roads[i].start;
                nextCar->roadIndex = roads[i].end;
            } else {
                roads[i].capacity--;
                currentCar->roadIndex = roads[i].start;
                nextCar->roadIndex = nextCar->roadIndex == roads[i].start? roads[i].end : nextCar->roadIndex;
            }
        }
    }
}

void printRoads(struct Road* roads, int numRoads) {
    for (int i = 0; i < numRoads; i++) {
        printf("Road %d: Start: %d, End: %d, Capacity: %d\n", i, roads[i].start, roads[i].end, roads[i].capacity);
    }
}

void printCars(struct Car* cars, int numCars) {
    for (int i = 0; i < numCars; i++) {
        printf("Car %d: Position: %d, Road Index: %d\n", i, cars[i].position, cars[i].roadIndex);
    }
}

int main() {
    // Initialize data structures
    struct Road roads[MAX_ROADS];
    initializeRoads(roads, MAX_ROADS);

    struct Car cars[MAX_CARS];
    initializeCars(cars, MAX_CARS);

    // Simulate traffic flow
    int numIterations = 100;
    for (int iteration = 0; iteration < numIterations; iteration++) {
        updateRoads(roads, cars, MAX_ROADS);
    }

    // Print results
    printRoads(roads, MAX_ROADS);
    printCars(cars, MAX_CARS);

    return 0;
}