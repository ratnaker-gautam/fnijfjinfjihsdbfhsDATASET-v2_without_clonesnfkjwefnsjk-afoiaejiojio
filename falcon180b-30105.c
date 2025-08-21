//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: accurate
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
    int waitTime;
} Car;

Car cars[MAX_CARS];
int numCars;

int roadWaitTime[MAX_ROADS];

void init() {
    srand(time(NULL));
    numCars = rand() % MAX_CARS + 1;
    for (int i = 0; i < numCars; i++) {
        cars[i].roadId = rand() % MAX_ROADS;
        cars[i].direction = rand() % 2;
        cars[i].speed = rand() % 5 + 1;
        cars[i].waitTime = rand() % MAX_WAIT_TIME + 1;
    }
    for (int i = 0; i < MAX_ROADS; i++) {
        roadWaitTime[i] = 0;
    }
}

void simulate() {
    for (int i = 0; i < numCars; i++) {
        int roadId = cars[i].roadId;
        int direction = cars[i].direction;
        int speed = cars[i].speed;
        int waitTime = cars[i].waitTime;

        if (direction == 0) {
            roadWaitTime[roadId] += speed;
        } else {
            roadWaitTime[roadId] -= speed;
        }

        if (roadWaitTime[roadId] > 0) {
            printf("Car %d is waiting at road %d\n", i + 1, roadId);
        } else if (roadWaitTime[roadId] < -speed) {
            printf("Car %d has passed road %d\n", i + 1, roadId);
        } else {
            printf("Car %d is traveling on road %d\n", i + 1, roadId);
        }

        if (waitTime > 0) {
            waitTime--;
        } else {
            cars[i].roadId = -1;
            cars[i].direction = 0;
            cars[i].speed = 0;
            cars[i].waitTime = 0;
            numCars--;
        }
    }
}

int main() {
    init();
    while (numCars > 0) {
        simulate();
    }
    return 0;
}