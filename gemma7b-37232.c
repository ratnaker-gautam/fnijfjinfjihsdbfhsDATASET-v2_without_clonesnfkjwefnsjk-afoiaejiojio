//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: detailed
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_CARS 10

typedef struct Car {
    int position;
    int direction;
    int speed;
} Car;

void initializeCars(Car *cars) {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].position = rand() % 100;
        cars[i].direction = rand() % 2;
        cars[i].speed = rand() % 5 + 1;
    }
}

void updateCars(Car *cars) {
    for (int i = 0; i < MAX_CARS; i++) {
        switch (cars[i].direction) {
            case 0:
                cars[i].position++;
                break;
            case 1:
                cars[i].position--;
                break;
        }

        cars[i].position = (cars[i].position + cars[i].speed) % 100;
    }
}

void printCars(Car *cars) {
    for (int i = 0; i < MAX_CARS; i++) {
        printf("Car %d: position %d, direction %d, speed %d\n", i + 1, cars[i].position, cars[i].direction, cars[i].speed);
    }
}

int main() {
    srand(time(NULL));

    Car cars[MAX_CARS];
    initializeCars(cars);

    for (int i = 0; i < 10; i++) {
        updateCars(cars);
        printCars(cars);
    }

    return 0;
}