//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: configurable
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3
#define SIMULATION_TIME 60

typedef struct Car {
    int lane;
    int position;
    int speed;
    int direction;
} Car;

void simulateTrafficFlow(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        cars[i].position++;
        switch (cars[i].direction) {
            case 1:
                if (cars[i].lane == MAX_LANE - 1) {
                    cars[i].direction = -1;
                }
                break;
            case -1:
                if (cars[i].lane == 0) {
                    cars[i].direction = 1;
                }
                break;
        }

        if (cars[i].position >= SIMULATION_TIME) {
            cars[i].position = 0;
        }
    }
}

int main() {
    Car cars[MAX_CARS];
    int numCars = 5;

    for (int i = 0; i < numCars; i++) {
        cars[i].lane = rand() % MAX_LANE;
        cars[i].position = rand() % SIMULATION_TIME;
        cars[i].speed = rand() % 5;
        cars[i].direction = rand() % 2;
    }

    simulateTrafficFlow(cars, numCars);

    for (int i = 0; i < numCars; i++) {
        printf("Car %d: Lane %d, Position %d, Speed %d, Direction %d\n", i, cars[i].lane, cars[i].position, cars[i].speed, cars[i].direction);
    }

    return 0;
}