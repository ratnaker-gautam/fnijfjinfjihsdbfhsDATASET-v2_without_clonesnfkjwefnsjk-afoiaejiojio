//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

#define MAX_CARS 10
#define MAX_ROAD 20

typedef struct Car {
    int position;
    int direction;
    int speed;
} Car;

Car cars[MAX_CARS];

void initializeCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].position = 0;
        cars[i].direction = 1;
        cars[i].speed = 5;
    }
}

void moveCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].position += cars[i].speed * cars[i].direction * 0.01;
    }
}

void checkCollisions() {
    for (int i = 0; i < MAX_CARS; i++) {
        for (int j = 0; j < MAX_CARS; j++) {
            if (i != j && cars[i].position == cars[j].position) {
                printf("Collision!\n");
                exit(0);
            }
        }
    }
}

void printCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        printf("Car %d: position %d, direction %d, speed %d\n", i, cars[i].position, cars[i].direction, cars[i].speed);
    }
}

int main() {
    initializeCars();
    moveCars();
    checkCollisions();
    printCars();

    return 0;
}