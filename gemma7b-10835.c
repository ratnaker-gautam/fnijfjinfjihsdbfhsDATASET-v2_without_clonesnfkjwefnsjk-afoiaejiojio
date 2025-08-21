//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: immersive
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_CARS 20

typedef struct Car {
    int x, y, direction, speed, lane;
} Car;

Car cars[MAX_CARS];

void initializeCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = 0;
        cars[i].y = 0;
        cars[i].direction = 0;
        cars[i].speed = 0;
        cars[i].lane = 0;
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

        if (cars[i].x > 10 || cars[i].x < 0) {
            cars[i].direction = (cars[i].direction + 1) % 4;
        }

        if (cars[i].y > 10 || cars[i].y < 0) {
            cars[i].direction = (cars[i].direction + 1) % 4;
        }
    }
}

void drawTrafficLight() {
    printf("Traffic Light Status:\n");
    for (int i = 0; i < MAX_CARS; i++) {
        switch (cars[i].lane) {
            case 0:
                printf("Car %d is at Lane 0\n", i);
                break;
            case 1:
                printf("Car %d is at Lane 1\n", i);
                break;
            case 2:
                printf("Car %d is at Lane 2\n", i);
                break;
            case 3:
                printf("Car %d is at Lane 3\n", i);
                break;
        }
    }
}

int main() {
    initializeCars();
    moveCars();
    drawTrafficLight();

    return 0;
}