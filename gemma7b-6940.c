//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3

typedef struct Car {
    int lane;
    int position;
    int speed;
} Car;

void simulateTrafficFlow(Car cars[], int numCars) {
    int i;
    for (i = 0; i < numCars; i++) {
        cars[i].position++;
        if (cars[i].position >= MAX_LANE) {
            cars[i].position = 0;
        }
        switch (cars[i].speed) {
            case 1:
                cars[i].lane = (cars[i].lane + 1) % MAX_LANE;
                break;
            case 2:
                cars[i].lane = (cars[i].lane - 1) % MAX_LANE;
                break;
            default:
                break;
        }
    }
}

int main() {
    Car cars[MAX_CARS];
    int numCars = 5;
    int time = 0;

    for (int i = 0; i < numCars; i++) {
        cars[i].lane = rand() % MAX_LANE;
        cars[i].position = rand() % MAX_LANE;
        cars[i].speed = rand() % 3 + 1;
    }

    while (time < 10) {
        simulateTrafficFlow(cars, numCars);
        time++;
    }

    return 0;
}