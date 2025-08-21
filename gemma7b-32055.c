//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: optimized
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

Car cars[MAX_CARS];

void initializeCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = 0;
        cars[i].y = 0;
        cars[i].direction = 0;
        cars[i].speed = 1;
    }
}

void moveCars() {
    for (int i = 0; i < MAX_CARS; i++) {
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

        cars[i].x = (cars[i].x < 0) ? 0 : (cars[i].x > 10) ? 10 : cars[i].x;
        cars[i].y = (cars[i].y < 0) ? 0 : (cars[i].y > 10) ? 10 : cars[i].y;
    }
}

int main() {
    initializeCars();
    moveCars();

    return 0;
}