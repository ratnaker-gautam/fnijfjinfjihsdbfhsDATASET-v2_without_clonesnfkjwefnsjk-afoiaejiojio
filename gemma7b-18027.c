//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10

typedef struct Car {
    int position;
    int direction;
    int speed;
    int lane;
} Car;

Car cars[MAX_CARS];

void initializeCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].position = 0;
        cars[i].direction = 1;
        cars[i].speed = 1;
        cars[i].lane = 0;
    }
}

void moveCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        switch (cars[i].direction) {
            case 1:
                cars[i].position++;
                break;
            case -1:
                cars[i].position--;
                break;
        }

        switch (cars[i].lane) {
            case 0:
                cars[i].position += 2;
                break;
            case 1:
                cars[i].position += 4;
                break;
            case 2:
                cars[i].position += 6;
                break;
        }

        if (cars[i].position > 100) {
            cars[i].direction = -1;
        }

        if (cars[i].position < 0) {
            cars[i].direction = 1;
        }
    }
}

void displayCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        printf("Car %d: position %d, direction %d, lane %d\n", i, cars[i].position, cars[i].direction, cars[i].lane);
    }
}

int main() {
    initializeCars();

    for (int i = 0; i < 100; i++) {
        moveCars();
        displayCars();
        sleep(1);
    }

    return 0;
}