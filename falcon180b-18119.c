//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_CARS 1000

typedef struct {
    int roadId;
    int speed;
    int direction;
    int position;
} Car;

int roadSpeed[MAX_ROADS];
int roadDirection[MAX_ROADS];
int roadPosition[MAX_ROADS];

int carCount[MAX_ROADS];

void initRoads() {
    for (int i = 0; i < MAX_ROADS; i++) {
        roadSpeed[i] = rand() % 101;
        roadDirection[i] = rand() % 2;
        roadPosition[i] = 0;
    }
}

void initCars() {
    srand(time(NULL));
    for (int i = 0; i < MAX_CARS; i++) {
        Car car;
        car.roadId = rand() % MAX_ROADS;
        car.speed = rand() % 101;
        car.direction = rand() % 2;
        car.position = 0;
        addCar(car);
    }
}

void addCar(Car car) {
    int roadId = car.roadId;
    int speed = car.speed;
    int direction = car.direction;
    int position = car.position;

    roadPosition[roadId] += speed * direction;
    if (roadPosition[roadId] > 100) {
        roadPosition[roadId] = 0;
    }

    carCount[roadId]++;
}

void moveCars() {
    for (int i = 0; i < MAX_ROADS; i++) {
        int count = carCount[i];
        for (int j = 0; j < count; j++) {
            roadPosition[i] += roadSpeed[i] * roadDirection[i];
            if (roadPosition[i] > 100) {
                roadPosition[i] = 0;
            }
        }
    }
}

int main() {
    initRoads();
    initCars();

    int simulationTime = 0;
    while (simulationTime < 1000) {
        moveCars();
        simulationTime++;
        printf("Simulation time: %d\n", simulationTime);
        for (int i = 0; i < MAX_ROADS; i++) {
            printf("Road %d: Speed %d, Direction %d, Position %d, Car Count %d\n", i, roadSpeed[i], roadDirection[i], roadPosition[i], carCount[i]);
        }
        printf("\n");
        sleep(1);
    }

    return 0;
}