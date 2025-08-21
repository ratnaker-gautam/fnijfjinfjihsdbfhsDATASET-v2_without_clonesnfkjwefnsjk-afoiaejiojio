//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: beginner-friendly
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_CARS 10

typedef struct Car {
    int x, y, direction, speed, lane;
} Car;

void simulateTrafficFlow(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        switch (cars[i].direction) {
            case 0:
                cars[i].x++;
                break;
            case 1:
                cars[i].y++;
                break;
            case 2:
                cars[i].x--;
                break;
            case 3:
                cars[i].y--;
                break;
        }

        if (cars[i].x > 10 || cars[i].x < 0) {
            cars[i].direction *= -1;
        }

        if (cars[i].y > 10 || cars[i].y < 0) {
            cars[i].direction *= -1;
        }
    }
}

int main() {
    srand(time(NULL));

    Car cars[MAX_CARS];
    int numCars = 5;

    for (int i = 0; i < numCars; i++) {
        cars[i].x = rand() % 11;
        cars[i].y = rand() % 11;
        cars[i].direction = rand() % 4;
        cars[i].speed = rand() % 3 + 1;
        cars[i].lane = rand() % 3;
    }

    simulateTrafficFlow(cars, numCars);

    for (int i = 0; i < numCars; i++) {
        printf("Car %d: x = %d, y = %d, direction = %d, speed = %d, lane = %d\n", i + 1, cars[i].x, cars[i].y, cars[i].direction, cars[i].speed, cars[i].lane);
    }

    return 0;
}