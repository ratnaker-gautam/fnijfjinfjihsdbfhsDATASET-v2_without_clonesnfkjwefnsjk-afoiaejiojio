//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10

typedef struct Car {
    int x;
    int y;
    int direction;
    int speed;
} Car;

void simulateTrafficFlow(Car *cars, int numCars) {
    for (int i = 0; i < numCars; i++) {
        cars[i].x++;
        switch (cars[i].direction) {
            case 0:
                cars[i].y++;
                break;
            case 1:
                cars[i].y--;
                break;
            case 2:
                cars[i].x--;
                break;
            case 3:
                cars[i].x++;
                break;
        }

        if (cars[i].x >= MAX_CARS) {
            cars[i].direction = (cars[i].direction + 1) % 4;
        } else if (cars[i].x <= 0) {
            cars[i].direction = (cars[i].direction - 1) % 4;
        }
    }
}

int main() {
    srand(time(NULL));

    Car cars[MAX_CARS];
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = rand() % MAX_CARS;
        cars[i].y = rand() % MAX_CARS;
        cars[i].direction = rand() % 4;
        cars[i].speed = rand() % 5 + 1;
    }

    simulateTrafficFlow(cars, MAX_CARS);

    for (int i = 0; i < MAX_CARS; i++) {
        printf("Car %d: x = %d, y = %d, direction = %d, speed = %d\n", i, cars[i].x, cars[i].y, cars[i].direction, cars[i].speed);
    }

    return 0;
}