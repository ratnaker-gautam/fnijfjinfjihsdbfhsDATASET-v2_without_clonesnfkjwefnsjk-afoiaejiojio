//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3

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
    }
}

int main() {
    srand(time(NULL));

    Car cars[MAX_CARS];
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].lane = rand() % MAX_LANE;
        cars[i].position = rand() % MAX_LANE;
        cars[i].speed = rand() % 5;
        cars[i].direction = rand() % 2;
    }

    int numCars = rand() % MAX_CARS;
    simulateTrafficFlow(cars, numCars);

    for (int i = 0; i < numCars; i++) {
        printf("Car %d: lane %d, position %d, speed %d, direction %d\n", i + 1, cars[i].lane, cars[i].position, cars[i].speed, cars[i].direction);
    }

    return 0;
}