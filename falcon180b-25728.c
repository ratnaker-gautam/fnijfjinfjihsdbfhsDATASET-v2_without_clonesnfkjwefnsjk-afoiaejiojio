//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_TIME 1000

typedef struct {
    int roadId;
    int carCount;
    int waitingCars;
} Road;

Road roads[MAX_ROADS];

void initRoads() {
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].roadId = i;
        roads[i].carCount = 0;
        roads[i].waitingCars = 0;
    }
}

void addCar(int roadId) {
    int index = roadId % MAX_ROADS;
    roads[index].carCount++;
    roads[index].waitingCars++;
}

void removeCar(int roadId) {
    int index = roadId % MAX_ROADS;
    roads[index].carCount--;
    roads[index].waitingCars--;
}

void printRoads() {
    for (int i = 0; i < MAX_ROADS; i++) {
        printf("Road %d: %d cars, %d waiting\n", i, roads[i].carCount, roads[i].waitingCars);
    }
}

int main() {
    srand(time(NULL));
    initRoads();

    int numCars = rand() % MAX_CARS + 1;
    printf("Simulating traffic flow with %d cars...\n", numCars);

    for (int i = 0; i < numCars; i++) {
        int roadId = rand() % MAX_ROADS;
        addCar(roadId);
        printf("Car %d enters road %d\n", i + 1, roadId);
    }

    int time = 0;
    while (time < MAX_TIME) {
        for (int i = 0; i < MAX_ROADS; i++) {
            if (roads[i].carCount > 0 && roads[i].waitingCars == 0) {
                printf("Cars move on road %d\n", i);
                removeCar(i);
            }
        }
        time++;
    }

    printRoads();

    return 0;
}