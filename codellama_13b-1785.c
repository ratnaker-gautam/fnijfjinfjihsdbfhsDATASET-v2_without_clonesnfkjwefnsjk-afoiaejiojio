//Code Llama-13B DATASET v1.0 Category: Traffic Flow Simulation ; Style: multivariable
// Traffic Flow Simulation
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TOTAL_CARS 1000
#define CAR_SPEED 50
#define TOTAL_LANES 4
#define LANE_WIDTH 10
#define CAR_LENGTH 4

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    int id;
    int lane;
    int speed;
    Point position;
} Car;

void initCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        cars[i].id = i;
        cars[i].lane = rand() % TOTAL_LANES;
        cars[i].speed = CAR_SPEED;
        cars[i].position.x = (i * CAR_LENGTH) % TOTAL_LANES;
        cars[i].position.y = 0;
    }
}

void simulateCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        if (cars[i].position.x == TOTAL_LANES - 1) {
            cars[i].position.x = 0;
        } else {
            cars[i].position.x++;
        }
    }
}

void printCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        printf("Car %d: Lane %d, Speed %d, Position (%d, %d)\n", cars[i].id, cars[i].lane, cars[i].speed, cars[i].position.x, cars[i].position.y);
    }
}

int main() {
    srand(time(NULL));

    Car cars[TOTAL_CARS];
    initCars(cars, TOTAL_CARS);

    int numCars = TOTAL_CARS;
    int numIterations = 1000;

    for (int i = 0; i < numIterations; i++) {
        simulateCars(cars, numCars);
        printCars(cars, numCars);
    }

    return 0;
}