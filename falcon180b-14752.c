//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100

typedef struct {
    int roadId;
    int carCount;
} Road;

Road roads[MAX_ROADS];

void initRoads() {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].roadId = i;
        roads[i].carCount = 0;
    }
}

void addCar(int roadId) {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        if (roads[i].roadId == roadId) {
            roads[i].carCount++;
            break;
        }
    }
}

void removeCar(int roadId) {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        if (roads[i].roadId == roadId) {
            roads[i].carCount--;
            break;
        }
    }
}

void printRoads() {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        printf("Road %d: %d cars\n", roads[i].roadId, roads[i].carCount);
    }
}

int main() {
    srand(time(NULL));
    initRoads();

    int numCars = rand() % MAX_CARS + 1;
    printf("Simulating %d cars...\n", numCars);

    int i;
    for (i = 0; i < numCars; i++) {
        int roadId = rand() % MAX_ROADS;
        addCar(roadId);
        printf("Car %d added to road %d\n", i + 1, roadId);
    }

    printRoads();

    for (i = 0; i < numCars; i++) {
        int roadId = rand() % MAX_ROADS;
        removeCar(roadId);
        printf("Car %d removed from road %d\n", i + 1, roadId);
    }

    printRoads();

    return 0;
}