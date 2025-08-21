//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 20

typedef struct Car {
    int x;
    int y;
    int direction;
    int speed;
} Car;

void simulateTrafficFlow(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        cars[i].x++;
        switch (cars[i].direction) {
            case 0:
                cars[i].y++;
                break;
            case 1:
                cars[i].x--;
                break;
            case 2:
                cars[i].y--;
                break;
            case 3:
                cars[i].x++;
                break;
        }
    }

    for (int i = 0; i < numCars; i++) {
        printf("Car %d: (x, y) = (%d, %d), direction = %d, speed = %d\n", i, cars[i].x, cars[i].y, cars[i].direction, cars[i].speed);
    }
}

int main() {
    srand(time(NULL));

    Car cars[MAX_CARS];
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = rand() % 10;
        cars[i].y = rand() % 10;
        cars[i].direction = rand() % 4;
        cars[i].speed = rand() % 5;
    }

    simulateTrafficFlow(cars, MAX_CARS);

    return 0;
}