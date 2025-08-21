//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANE 3
#define MAX_CARS 10

typedef struct Car {
    int lane;
    int position;
    int speed;
    int direction;
} Car;

void simulateTrafficFlow(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        cars[i].position++;
        if (cars[i].position >= 10) {
            cars[i].position = 0;
        }
        switch (cars[i].direction) {
            case 0:
                cars[i].lane = (cars[i].lane + 1) % NUM_LANE;
                break;
            case 1:
                cars[i].lane = (cars[i].lane - 1) % NUM_LANE;
                break;
            default:
                break;
        }
    }
}

int main() {
    srand(time(NULL));

    Car cars[MAX_CARS];
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].lane = rand() % NUM_LANE;
        cars[i].position = rand() % 10;
        cars[i].speed = rand() % 5;
        cars[i].direction = rand() % 2;
    }

    int numCars = rand() % MAX_CARS;

    simulateTrafficFlow(cars, numCars);

    for (int i = 0; i < numCars; i++) {
        printf("Car %d: lane %d, position %d, speed %d, direction %d\n", i, cars[i].lane, cars[i].position, cars[i].speed, cars[i].direction);
    }

    return 0;
}