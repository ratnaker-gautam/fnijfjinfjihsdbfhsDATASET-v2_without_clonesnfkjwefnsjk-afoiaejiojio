//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANE 3
#define NUM_CARS 5

typedef struct Car {
    int lane;
    int speed;
    int position;
    int direction;
} Car;

void simulateTrafficFlow(Car cars[], int numCars) {
    int i, j, time = 0;

    for (i = 0; i < numCars; i++) {
        cars[i].position = 0;
        cars[i].direction = 1;
    }

    while (time < 100) {
        for (i = 0; i < numCars; i++) {
            switch (cars[i].direction) {
                case 1:
                    cars[i].position++;
                    if (cars[i].position >= NUM_LANE - 1) {
                        cars[i].direction = -1;
                    }
                    break;
                case -1:
                    cars[i].position--;
                    if (cars[i].position <= 0) {
                        cars[i].direction = 1;
                    }
                    break;
            }
        }

        time++;
    }

    for (i = 0; i < numCars; i++) {
        printf("Car %d position: %d, lane: %d\n", i + 1, cars[i].position, cars[i].lane);
    }
}

int main() {
    Car cars[NUM_CARS];

    simulateTrafficFlow(cars, NUM_CARS);

    return 0;
}