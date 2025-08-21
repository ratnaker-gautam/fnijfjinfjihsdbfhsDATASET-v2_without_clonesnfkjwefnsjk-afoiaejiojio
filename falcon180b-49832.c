//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int id;
    int speed;
    int lane;
    int position;
    int direction;
} Car;

void createCars(Car cars[], int numCars) {
    srand(time(NULL));
    for (int i = 0; i < numCars; i++) {
        cars[i].id = i + 1;
        cars[i].speed = rand() % 6 + 1;
        cars[i].lane = rand() % 3;
        cars[i].position = -50 + (i * 10);
        cars[i].direction = rand() % 2;
    }
}

void moveCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        if (cars[i].direction == 0) {
            cars[i].position += cars[i].speed;
            if (cars[i].position >= 50) {
                cars[i].direction = 1;
            }
        } else {
            cars[i].position -= cars[i].speed;
            if (cars[i].position <= -50) {
                cars[i].direction = 0;
            }
        }
    }
}

void printCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        printf("Car %d is at position %d, moving at %d mph in lane %d.\n", cars[i].id, cars[i].position, cars[i].speed, cars[i].lane);
    }
}

int main() {
    Car cars[10];
    int numCars = 10;

    createCars(cars, numCars);

    while (1) {
        moveCars(cars, numCars);
        printCars(cars, numCars);
        printf("\n");
        fflush(stdout);
        usleep(100000);
    }

    return 0;
}