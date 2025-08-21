//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>

#define MAX_CARS 10

typedef struct Car {
    int x;
    int y;
    int direction;
    int speed;
} Car;

Car cars[MAX_CARS];

void simulateTrafficFlow() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x++;
        switch (cars[i].direction) {
            case 0:
                if (cars[i].x >= 10) {
                    cars[i].direction = 1;
                }
                break;
            case 1:
                if (cars[i].x >= 20) {
                    cars[i].direction = 2;
                }
                break;
            case 2:
                if (cars[i].x >= 30) {
                    cars[i].direction = 3;
                }
                break;
            case 3:
                if (cars[i].x >= 40) {
                    cars[i].direction = 0;
                }
                break;
        }
    }
}

int main() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = 0;
        cars[i].y = 0;
        cars[i].direction = 0;
        cars[i].speed = rand() % 5 + 1;
    }

    simulateTrafficFlow();

    for (int i = 0; i < MAX_CARS; i++) {
        printf("Car %d: x = %d, y = %d, direction = %d, speed = %d\n", i, cars[i].x, cars[i].y, cars[i].direction, cars[i].speed);
    }

    return 0;
}