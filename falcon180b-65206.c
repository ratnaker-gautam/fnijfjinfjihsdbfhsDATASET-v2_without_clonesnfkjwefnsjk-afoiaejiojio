//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: grateful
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
} Road;

typedef struct {
    int roadId;
    int waitTime;
} Car;

Road roads[MAX_ROADS];
Car cars[MAX_CARS];
int numRoads, numCars;

void generateRoads() {
    srand(time(NULL));
    numRoads = rand() % MAX_ROADS + 1;
    for (int i = 0; i < numRoads; i++) {
        roads[i].roadId = i + 1;
        roads[i].direction = rand() % 2;
        roads[i].speed = rand() % 101;
    }
}

void generateCars() {
    srand(time(NULL));
    numCars = rand() % MAX_CARS + 1;
    for (int i = 0; i < numCars; i++) {
        cars[i].roadId = rand() % numRoads + 1;
        cars[i].waitTime = rand() % MAX_WAIT_TIME + 1;
    }
}

void printRoads() {
    printf("Roads:\n");
    for (int i = 0; i < numRoads; i++) {
        printf("Road %d: Speed %d, Direction %d\n", roads[i].roadId, roads[i].speed, roads[i].direction);
    }
}

void printCars() {
    printf("Cars:\n");
    for (int i = 0; i < numCars; i++) {
        printf("Car %d: Road %d, Wait Time %d\n", i + 1, cars[i].roadId, cars[i].waitTime);
    }
}

int main() {
    generateRoads();
    generateCars();

    printf("Traffic Flow Simulation:\n");
    printRoads();
    printCars();

    return 0;
}