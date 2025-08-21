//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_WAIT_TIME 5

typedef struct {
    int roadId;
    int direction;
    int speed;
} Car;

typedef struct {
    int roadId;
    int waitTime;
} Road;

void initCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        cars[i].roadId = rand() % MAX_ROADS;
        cars[i].direction = rand() % 2;
        cars[i].speed = rand() % 5 + 1;
    }
}

void initRoads(Road roads[], int numRoads) {
    for (int i = 0; i < numRoads; i++) {
        roads[i].roadId = i;
        roads[i].waitTime = rand() % MAX_WAIT_TIME + 1;
    }
}

void printCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        printf("Car %d is on road %d going %s with speed %d\n", i, cars[i].roadId, cars[i].direction == 0? "left" : "right", cars[i].speed);
    }
}

void printRoads(Road roads[], int numRoads) {
    for (int i = 0; i < numRoads; i++) {
        printf("Road %d has a wait time of %d seconds\n", roads[i].roadId, roads[i].waitTime);
    }
}

int main() {
    srand(time(NULL));

    Car cars[MAX_CARS];
    Road roads[MAX_ROADS];

    int numCars = rand() % MAX_CARS + 1;
    initCars(cars, numCars);

    int numRoads = rand() % MAX_ROADS + 1;
    initRoads(roads, numRoads);

    int currentTime = 0;

    while (currentTime < 100) {
        printf("Current time: %d seconds\n", currentTime);
        printCars(cars, numCars);
        printRoads(roads, numRoads);

        for (int i = 0; i < numCars; i++) {
            int roadId = cars[i].roadId;
            int direction = cars[i].direction;
            int speed = cars[i].speed;

            if (direction == 0) {
                roadId--;
            } else {
                roadId++;
            }

            if (roadId < 0 || roadId >= MAX_ROADS) {
                printf("Car %d has left the simulation\n", i);
                numCars--;
                i--;
                continue;
            }

            int waitTime = roads[roadId].waitTime;

            if (currentTime + speed < waitTime) {
                currentTime += speed;
            } else {
                currentTime = waitTime;
            }

            cars[i].roadId = roadId;
        }

        currentTime++;
    }

    return 0;
}